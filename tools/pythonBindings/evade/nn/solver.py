import tensorflow as _tf
import tensorflow_probability as _tfp
import pandas as _pd
import numpy as _np
import evade._util as _util
import time as _time
import yaml as _yaml

class NNSolver():
    def __init__(self, model, tfModel, inputCsv, outputCsv, configYaml):
        self._model = model
        self._tfModel = tfModel
        self._inputDf = _pd.read_csv(inputCsv, sep='\t')
        self._outputDf = _pd.read_csv(outputCsv, sep='\t')
        self._inputDf.rename(columns={'Unnamed: 0':'index'}, inplace=True)
        self._initSettings(configYaml)

    @_tf.function(jit_compile=True)
    def _initTrainStep(self):
        with _tf.GradientTape() as tape:
            y_pred = self._nnModel(self._rho, training = True)
            loss = _tf.reduce_mean(_tf.square(y_pred-self._initLinear))
        grads = tape.gradient(loss, self._nnModel.trainable_weights)
        self._optimizer.apply_gradients(zip(grads, self._nnModel.trainable_weights))
        return loss
    
    @_tf.function(jit_compile=True)
    def _train_step(self, mode):
        with _tf.GradientTape() as tape:
            y_pred = self._nnModel(self._rho, training = True)
            loss = _tf.reduce_mean(self._tfModel.loss(
                    self._rho, 
                    y_pred, 
                    self._parameters, 
                    self._indices, 
                    self._falseVacuum,
                    mode
                ))
        grads = tape.gradient(loss, self._nnModel.trainable_weights)
        self._optimizer.apply_gradients(zip(grads, self._nnModel.trainable_weights))
        return loss

    @_tf.function()
    def _bounceLoss(self, bounces):
        return _tf.sqrt(((bounces[0] - bounces[1])**2 + (bounces[0] - bounces[2])**2 + (bounces[1] - bounces[2])**2))

    @_tf.function()
    def _bounces(self, training = False):
        # rho needs to be rank 2 for batch jacobian
        rhoForD = self._rho[...,_tf.newaxis]
        with _tf.GradientTape(watch_accessed_variables=False) as tape:
            tape.watch(rhoForD)
            phi = self._nnModel(rhoForD, training = training)
        # remove x axis from dphi, there is only one rho
        dPhi = _tf.squeeze(tape.batch_jacobian(phi, rhoForD), axis = -1)

        # kinetic term
        kineticTerm = 0.5*_tf.reduce_sum(_tf.square(dPhi), axis=-1)
        # potential term
        potentialTerm = self._tfModel.potential(phi, self._parameters, self._indices) - self._initPot

        # integrate in the 3 different ways
        bounceBoth = 2*_np.pi**2*_tfp.math.trapz(self._rho**3*(kineticTerm + potentialTerm), x=self._rho)
        bounceKinetic = 2/(1+3)*2*_np.pi**2*_tfp.math.trapz(self._rho**3*kineticTerm, x=self._rho)
        bouncePotential = 2/(1-3)*2*_np.pi**2*_tfp.math.trapz(self._rho**3*potentialTerm, x=self._rho)

        bounces = _tf.stack([bounceBoth, bounceKinetic, bouncePotential])

        return bounces
    
    def solveSingle(self, index, rhoN, rhoMax, allFields = False, TeV = True) -> _util.SolverResult:
        self._extractedValues = _util.extractIndex(self._model, self._inputDf, self._outputDf, index, TeV=TeV)
        
        if allFields:
            self._relevantFields = _tf.constant(_np.full_like(self._extractedValues.relevantFields, True), dtype=_tf.bool)
        else:
            self._relevantFields = _tf.constant(self._extractedValues.relevantFields, dtype=_tf.bool)

        self._parameters = _tf.constant(self._extractedValues.parameters, dtype=_tf.float32)
        self._indices = _tf.cast(_tf.squeeze(_tf.where(self._relevantFields), axis=1), dtype=_tf.int32)
        self._falseVacuum = _tf.constant(self._extractedValues.initVevs[self._relevantFields], dtype=_tf.float32)
        self._trueVacuum = _tf.constant(self._extractedValues.targetVevs[self._relevantFields], dtype=_tf.float32)
        self._initPot = _tf.constant(self._extractedValues.initPot, dtype=_tf.float32)

        self._rho = _tf.cast(_tf.linspace(0.0, rhoMax, rhoN), dtype=_tf.float32)
        self._initLinear = _tf.linspace(self._trueVacuum, self._falseVacuum, rhoN)
        self._initZeros = _tf.concat([[-1], _tf.zeros(len(self._rho) -1)], 0)

        self._initModel(rhoN)
        self._train()

        return _util.SolverResult(
            self._rho.numpy(), 
            self._nnModel.predict(self._rho, batch_size=len(self._rho)),
            self._extractedValues.evadeBounce,
            self._bounces().numpy(),
            self._bounceLoss(self._bounces()).numpy(),
            None,
            self._trueVacuum.numpy(),
            self._falseVacuum.numpy(),
            self._indices.numpy(),
            self._parameters.numpy()
        )

    def _initModel(self, batchSize):
        inputLayer = _tf.keras.layers.Input(shape=(1,), batch_size=batchSize)

        # single output
        hidden = inputLayer
        for _ in range(self._hiddenLayers):
            hidden = _tf.keras.layers.Dense(self._neurons, activation=self._activation)(hidden)
        outputLayer = _tf.keras.layers.Dense(_tf.size(self._indices), activation='sigmoid')(hidden)

        outputLayer = self._trueVacuum + outputLayer * (self._falseVacuum - self._trueVacuum)

        self._optimizer = _tf.keras.optimizers.Adam(learning_rate=self._initLR)
        model = _tf.keras.Model(inputs=inputLayer, outputs=outputLayer)
        model.summary()
        self._nnModel = model

    def _train(self):
        for epoch in range(self._initEpochs):
            loss = self._initTrainStep()
            if epoch % 100 == 0:
                print(f'initEpoch: {epoch}, initLoss: {loss:.6f}')

        self._optimizer = _tf.keras.optimizers.Adam(learning_rate=self._mainLR)

        loss = self._train_step(0)
        start = _time.time()
        for epoch in range(self._mainEpochs):
            loss = self._train_step(0)
            if epoch % 1000 == 0:
                print(f'epoch: {epoch}, loss: {loss:.9f}, time per epoch: {1000*(_time.time()-start)/(epoch+1):.3f} ms')

    def _initSettings(self, yamlFile):
        config = _yaml.safe_load(open(yamlFile, 'r'))

        self._initEpochs = config['initEpochs']
        self._mainEpochs = config['mainEpochs']

        self._initLR = config['initLr']
        self._mainLR = config['mainLr']

        self._hiddenLayers = config['hiddenLayers']
        self._neurons = config['hiddenUnits']
        self._activation = config['activation']
        