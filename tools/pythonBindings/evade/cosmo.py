from time import time as _time
import pandas as _pd
import numpy as _np
from functools import lru_cache as _lru_cache
from cosmoTransitions.pathDeformation import fullTunneling as _ft
from cosmoTransitions.tunneling1D import SingleFieldInstanton as _sfi
from cosmoTransitions.tunneling1D import PotentialError as _PotentialError
import os as _os
import multiprocessing as _mp
from datetime import timedelta as _timedelta

from . import _util
from . import plotting as _plotting

class CosmoSolver():
    def __init__(self, model, inputCsv, outputCsv, tfModel = None):
        self._model = model
        self._tfModel = tfModel
        self._inputDf = _pd.read_csv(inputCsv, sep='\t')
        self._outputDf = _pd.read_csv(outputCsv, sep='\t')
        self._inputDf.rename(columns={'Unnamed: 0':'index'}, inplace=True)
    
    def _reducedV(self, nonZeroFields):
        return _np.array(self._model.V(self._extractedValues.parameters, _util.nonZeroToFull(nonZeroFields, self._extractedValues.relevantFields)))
    
    def _reducedGrad(self, nonZeroFields):
        return _np.array(self._model.dV(self._extractedValues.parameters, _util.nonZeroToFull(nonZeroFields, self._extractedValues.relevantFields)))[self._extractedValues.relevantFields]
    
    def _solveCosmo(self, silence = False):
        def cosmoV(X):
            if len(X.shape) == 1:
                X = X[_np.newaxis,...]
            return _np.array([self._reducedV(x) for x in X])
        def cosmodV(X):
            return _np.array([self._reducedGrad(x) for x in X])
        
        extraParam = {}
        if silence:
            extraParam = {'verbose': False}

        trueVacuum = self._extractedValues.targetVevs[self._extractedValues.relevantFields]
        falseVacuum = self._extractedValues.initVevs[self._extractedValues.relevantFields]
        cosmoResult = _ft([trueVacuum, falseVacuum], cosmoV, cosmodV,
                tunneling_init_params={'alpha':3}, deformation_deform_params=extraParam)
        rho, phi, dPhi = cosmoResult.profile1D.R, cosmoResult.Phi, cosmoResult.profile1D.dPhi
        return _util.SolverResult(
            rho,
            phi,
            self._extractedValues.evadeBounce,
            self._allBounces(rho, phi, dPhi),
            self._bounceLoss(self._allBounces(rho, phi, dPhi)),
            cosmoResult.action,
            trueVacuum,
            falseVacuum,
            _np.squeeze(_np.argwhere(self._extractedValues.relevantFields), axis=1),
            self._extractedValues.parameters
        )
    
    def _straightToFull(self, y_straight):
        return self._extractedValues.targetVevs + y_straight * self._straightDirection

    def _straightV(self, y_straight):
            return self._model.V(self._extractedValues.parameters, self._straightToFull(y_straight)) - self._extractedValues.initPot
    
    def _straightGrad(self, y_straight):
            return _np.dot(self._model.dV(self._extractedValues.parameters, self._straightToFull(y_straight)), self._straightDirection)
    
    def _solveCosmoStraight(self):
        self._distance = _np.sqrt(_np.sum(_np.square((self._extractedValues.initVevs - self._extractedValues.targetVevs)), axis=-1))
        self._straightDirection = (self._extractedValues.initVevs - self._extractedValues.targetVevs)/self._distance

        def cosmoV(X):
            if isinstance(X, _np.ndarray):
                return _np.array([self._straightV(x) for x in X])
            else:
                return self._straightV(X)
        def cosmoDV(X):
            if isinstance(X, _np.ndarray):
                return _np.array([self._straightGrad(x) for x in X])
            else:
                return self._straightGrad(X)
            
        sfi_object = _sfi(0, self._distance, cosmoV, cosmoDV, alpha=3)
        profile = sfi_object.findProfile()
        return _util.SolverResult(
            profile.R,
            _np.array([self._straightToFull(phi)[self._extractedValues.relevantFields] for phi in profile.Phi]), 
            self._extractedValues.evadeBounce,
            None,
            None,
            sfi_object.findAction(profile),
            self._extractedValues.targetVevs[self._extractedValues.relevantFields],
            self._extractedValues.initVevs[self._extractedValues.relevantFields],
            _np.squeeze(_np.argwhere(self._extractedValues.relevantFields), axis=1),
            self._extractedValues.parameters
        )
    
    def _allBounces(self, rho, phi, dPhi):
        if self._tfModel is None:
            return None
        import tensorflow as _tf
        import tensorflow_probability as _tfp

        relevantFields = _tf.constant(self._extractedValues.relevantFields, dtype=_tf.bool)
        parameters = _tf.constant(self._extractedValues.parameters, dtype=_tf.float32)
        indices = _tf.cast(_tf.squeeze(_tf.where(relevantFields), axis=1), dtype=_tf.int32)

        rho = _tf.cast(rho, dtype=_tf.float32)
        phi = _tf.cast(phi, dtype=_tf.float32)
        dPhi = _tf.cast(dPhi, dtype=_tf.float32)

        # kinetic term
        kineticTerm = 0.5*_tf.square(dPhi)
        # potential term
        potentialTerm = self._tfModel.potential(phi, parameters, indices) - self._extractedValues.initPot

        # integrate in the 3 different ways
        bounceBoth = 2*_np.pi**2*_tfp.math.trapz(rho**3*(kineticTerm + potentialTerm), x=rho)
        bounceKinetic = 2/(1+3)*2*_np.pi**2*_tfp.math.trapz(rho**3*kineticTerm, x=rho)
        bouncePotential = 2/(1-3)*2*_np.pi**2*_tfp.math.trapz(rho**3*potentialTerm, x=rho)

        return _np.array([bounceBoth.numpy(), bounceKinetic.numpy(), bouncePotential.numpy()])
    
    def _bounceLoss(self, bounces):
        if bounces is None:
            return None
        return _np.sqrt(((bounces[0] - bounces[1])**2 + (bounces[0] - bounces[2])**2 + (bounces[1] - bounces[2])**2))
    
    def solveSingleAndPlot(self, index):
        self._extractedValues = _util.extractIndex(self._model, self._inputDf, self._outputDf, index)
        
        start = _time()
        cosmoResult = self._solveCosmo()
        pathDeformTime = _time()-start
        start = _time()
        straightCosmoResult = self._solveCosmoStraight()
        straightTime = _time()-start

        print(f'cosmo path deformation runtime {pathDeformTime}')
        print(f'cosmo straight runtime {straightTime}')

        print('cosmo bounce', cosmoResult.cosmoBounce)
        print(f'straight cosmo bounce {straightCosmoResult.cosmoBounce}')
        print(f'evade bounce {self._extractedValues.evadeBounce}')

        print(f'cosmo bounces {cosmoResult.bounces}')
        print(f'cosmo bounce loss {cosmoResult.bouncesLoss}')

        _plotting.plot([cosmoResult, straightCosmoResult], ['path deformation', 'straight'], self._model)  

    def solveSingle(self, index, silence = False, TeV = True) -> _util.SolverResult:
        self._extractedValues = _util.extractIndex(self._model, self._inputDf, self._outputDf, index, TeV = TeV)
        if not silence:
            print(f'Running {index}, with {sum(self._extractedValues.relevantFields)} fields')
        cosmoResult = self._solveCosmo(silence=silence)
        return cosmoResult
    
    def solveSingleStraight(self, index, silence = False, TeV = True) -> _util.SolverResult:
        self._extractedValues = _util.extractIndex(self._model, self._inputDf, self._outputDf, index, TeV = TeV)
        if not silence:
            print(f'Running {index}, with straight path approximation.')
        cosmoResult = self._solveCosmoStraight()
        return cosmoResult

    def showWorstCase(self, resultCsv):
        # find points that were long lived and are not short lived
        resultDf = _pd.read_csv(resultCsv, sep='\t')
        allIndices = _np.unique(resultDf['index'].to_numpy())
        foundIndices = []
        differences = []
        for index in allIndices:
            targetRows = resultDf[resultDf['index'] == index]
            targetRows = targetRows[targetRows['B'] >= 0]
            if len(targetRows) == 0:
                continue
            evadeBounce = targetRows['B'].min()
            cosmoBounce = targetRows['cosmoBounce'].values[0]
            if evadeBounce > 440 and cosmoBounce < 390 and cosmoBounce > 0:
                foundIndices.append(index)
                differences.append(evadeBounce-cosmoBounce)
        if len(foundIndices) == 0:
            print('Path deformation did not exclude additional parameter points.')
            return
        # run the point with the biggest difference
        worstIndex = foundIndices[_np.argmax(differences)]
        print(f'Largest difference at {worstIndex}')
        self.solveSingleAndPlot(worstIndex)

# each process is calling this function on his own
# and since it is cached every process then has its own solver object
# without always creating new solvers
@_lru_cache()
def _getSolver(model, inputCsv, outputCsv):
    return CosmoSolver(model, inputCsv, outputCsv)

def _worker_function(index, model, inputCsv, outputCsv, nIndices, worker, progress, totalTime, lock, silence):
    solver = _getSolver(model, inputCsv, outputCsv)
    start = _time()
    try:
        result = solver.solveSingle(index, silence = silence)
    except _util.StableError:
        return -2
    except _util.ExtractionError as e:
        if not silence:
            print(f'Error for {index}: {e}')
        return -1
    except (_PotentialError, ValueError) as e:
        if not silence:
            print(f'Cosmo failed for {index}: {e}')
        return -1#solver._extractedValues.evadeBounce
    finally:
        runtime = _time() - start
        with lock:
            progress.value += 1
            totalTime.value += runtime
            print(f'{progress.value}/{nIndices}, estimated {str(_timedelta(seconds=totalTime.value/worker/progress.value*(nIndices-progress.value))).split(".")[0]} remaining')

    bounce = result.cosmoBounce
    evadeBounce = result.evadeBounce
    
    if bounce < 0:
        if not silence:
            print(f'Cosmo bounce was smaller than 0 for {index}. Falling back to EVDAE.')
        return -1#evadeBounce
    if evadeBounce < bounce:
        # TODO handle this case properly
        #raise ValueError(f'\n\nEvade bounce {evadeBounce} is smaller than cosmo bounce {bounce} for {index}\n\n')
        return -1#evadeBounce
    
    return bounce

def runWithMP(model, inputCsv, outputCsv, resultCsv, worker = _os.cpu_count(), silence = True):
    # check that result path is valid before starting
    if not _os.path.exists(resultCsv):
        # try to create the file
        try:
            with open(resultCsv, 'w') as f:
                pass
        except FileNotFoundError:
            raise FileNotFoundError(f'Could not create file {resultCsv}')
    outputDf = _pd.read_csv(outputCsv, sep='\t')
    allIndices = _np.unique(outputDf['index'].to_numpy())
    # shuffle to avoid clumps of skipped parameter points (smoother time estimation)
    _np.random.shuffle(allIndices)
    # for progress tracking
    manager = _mp.Manager()
    progress = manager.Value('i', 0)
    totalTime = manager.Value('f', 0)
    lock = manager.Lock()
    # run
    start = _time()
    with _mp.Pool(worker, initargs=progress) as p:
        inputGenerator = ((allIndices[i], model, inputCsv, outputCsv, len(allIndices), worker, progress, totalTime, lock, silence) for i in range(len(allIndices)))
        result = p.starmap_async(_worker_function, inputGenerator)
        result.wait()
    result = result.get()
    # save to file
    outputDf['cosmoBounce'] = -1.0
    for i, index in enumerate(allIndices):
        outputDf.loc[outputDf['index']==index, 'cosmoBounce'] = result[i]
    outputDf.to_csv(resultCsv, sep='\t')
    print(f'finished in {_time()-start} s')
