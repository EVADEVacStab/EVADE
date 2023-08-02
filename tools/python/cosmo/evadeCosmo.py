import time
import pandas as pd
import numpy as np
from functools import partial, lru_cache
import matplotlib.pyplot as plt
from cosmoTransitions.pathDeformation import fullTunneling as ft
from cosmoTransitions.tunneling1D import SingleFieldInstanton as sfi
import os
import multiprocessing
from datetime import timedelta

class CosmoSolver():
    def __init__(self, model, inputCsv, outputCsv):
        self._model = model
        self._inputDf = pd.read_csv(inputCsv, sep='\t')
        self._outputDf = pd.read_csv(outputCsv, sep='\t')
        self._inputDf.rename(columns={'Unnamed: 0':'index'}, inplace=True)
        # outputDf.rename(columns={'Unnamed: 0':'index'}, inplace=True)

    def _extractValues(self, index):
         # extract values from dataframe
        inRow = self._inputDf[self._inputDf['index'] == index]
        outRows = self._outputDf[self._outputDf['index'] == index]

        assert not inRow.empty, 'Index not found in dataframe'
        self._p = np.squeeze(np.array([inRow[key] for key in self._model.parameterNames]))
        # GeV to TeV
        self._p *= 1e-3**np.array(self._model.parameterMassDims)

        self._evadeBounce = outRows[outRows['B'] >= 0]['B'].min()
        initRow = outRows[outRows['B'] == -2]
        if len(initRow) == 0:
            self._evadeBounce = -6
            return
        initPot = initRow['V'].values[0]*1e-12
        initVevs = initRow.loc[:,'V':].iloc[:,1:].to_numpy()[0]*1e-3
        targetRow = outRows[outRows['B'] == self._evadeBounce]
        if len(targetRow) == 0:
            self._evadeBounce = -2
            return
        targetPot = targetRow['V'].values[0]*1e-12
        targetVevs = targetRow.loc[:,'V':].iloc[:,1:].to_numpy()[0]*1e-3
        self._evadePotParams = [targetRow['lam'].values[0], targetRow['A'].values[0], targetRow['Msq'].values[0]]
        self._relevantFields = [initVevs[i] != 0 or targetVevs[i] != 0 for i in range(len(initVevs))]
        self._target = targetVevs[self._relevantFields]    
        
        # define grad for the considered directions only
        def reducedGrad(nonZeroFields, i):
            v = self._nonZeroToFull(nonZeroFields)
            return self._model.dV(self._p, v)[i]
        self._grad = np.array([partial(reducedGrad, i=i) for i in range(len(initVevs))])[self._relevantFields]

        if not self._test(initVevs, targetVevs, initPot, targetPot):
            self._evadeBounce = -7
            return
        
        self._false_vacuum = initVevs[self._relevantFields]
        self._true_vacuum = targetVevs[self._relevantFields]
        self._initPot = initPot
        self._distance = np.sqrt(np.sum(np.square((self._false_vacuum - self._true_vacuum)), axis=-1))
        self._direction = (self._false_vacuum - self._true_vacuum)/self._distance

    def _test(self, initVevs, targetVevs, initPot, targetPot, atol=1e-6):
        # TODO expand tests and test gradient
        result = np.allclose(initVevs[self._relevantFields], np.array(self._model.initialVacuum(self._p))[self._relevantFields], atol=atol)
        result = result and np.isclose(self._reducedV(initVevs[self._relevantFields]), initPot, atol=atol)
        result = result and np.isclose(self._reducedV(targetVevs[self._relevantFields]), targetPot, atol=atol)
        result = result and self._reducedV(targetVevs[self._relevantFields]) < self._reducedV(initVevs[self._relevantFields])
        return result

    def _nonZeroToFull(self, nonZeroFields):
        return [nonZeroFields[sum(self._relevantFields[:field_index])] if self._relevantFields[field_index] else 0.0 for field_index in range(len(self._relevantFields))]

    def _reducedV(self, nonZeroFields):
        v = self._nonZeroToFull(nonZeroFields)
        return self._model.V(self._p, v)
    
    def _solveCosmo(self, silence = False):
        def cosmoV(X):
            if len(X.shape) == 1:
                X = X[np.newaxis,...]
            return [self._reducedV(x) for x in X]
        def cosmodV(X):
            return np.array([[self._grad[i](x) for i in range(len(self._direction))] for x in X])
        if silence:
            extraParam = {'verbose': False}
        else:
            extraParam = {}
        try: 
            return ft([self._true_vacuum, self._false_vacuum], cosmoV, cosmodV, 
                    tunneling_init_params={'alpha':3}, deformation_deform_params=extraParam)
        except:
            print('Cosmo failed to run!')
            return None
    
    def _solveCosmoStraight(self):
        def straightGrad(y_straight):
            y = self._true_vacuum + y_straight * self._direction
            gradComponents = [self._grad[i](y) for i in range(len(self._direction))]
            return np.dot(gradComponents, self._direction)
        def cosmoV(X):
            if isinstance(X, np.ndarray):
                return np.array([self._straightV(x) for x in X])
            else:
                return self._straightV(X)
        def cosmoDV(X):
            if isinstance(X, np.ndarray):
                return np.array([straightGrad(x) for x in X])
            else:
                return straightGrad(X)
        sft_object = sfi(0, self._distance, cosmoV, cosmoDV, alpha=3)
        profile = sft_object.findProfile()
        rho = profile.R
        phi = [self._true_vacuum + y_straight * self._direction for y_straight in profile.Phi]
        return rho, phi, sft_object.findAction(profile)
    
    def solveAndPlot(self, index):
        self._extractValues(index)
        start = time.time()
        cosmoResult = self._solveCosmo()
        pathDeformTime = time.time()-start
        start = time.time()
        straightCosmoRho, straightCosmoPhi, straightCosmoBounce = self._solveCosmoStraight()
        straightTime = time.time()-start

        print('cosmo bounce', cosmoResult.action)
        print(f'straight cosmo bounce {straightCosmoBounce}')
        print(f'evade bounce {self._evadeBounce}')

        print(f'cosmo path deformation runtime {pathDeformTime}')
        print(f'cosmo straight runtime { straightTime}')


        def plot1D(x, y, label):
            plt.plot(x, (np.sum((y-self._target)**2, axis=-1)), label = label)
        plt.title('squared distance to true vacuum')
        plt.xlabel(r'$\rho$')
        plt.ylabel(r'$\left(\phi(\rho)-\phi_{true}\right)^2$')
        plot1D(cosmoResult.profile1D.R, cosmoResult.Phi, 'cosmo')
        plot1D(straightCosmoRho, straightCosmoPhi, 'straight cosmo')
        plt.legend()

        plt.figure()
        plt.title('potential value along path')
        plt.xlabel(r'$\rho$')
        plt.ylabel(r'$V\left(\phi(\rho)\right)$')
        plt.plot(cosmoResult.profile1D.R, [self._reducedV(y) for y in cosmoResult.Phi], label='cosmo')
        plt.plot(straightCosmoRho, [self._reducedV(y) for y in straightCosmoPhi], label='straight cosmo')
        plt.legend()

        plt.show()

    def _straightV(self, y_straight):
            y = self._true_vacuum + self._direction * y_straight
            return self._reducedV(y) - self._initPot
    
    def plot1DPot(self, index):
        self._extractValues(index)
        def pot1DEvade(y):
            return self._evadePotParams[0]*y**4-abs(self._evadePotParams[1])*1e-3*y**3+self._evadePotParams[2]*1e-6*y**2
        y = np.linspace(0, self._distance, 1000)
        y_straight = np.linspace(self._distance, 0, 1000)
        plt.plot(y, pot1DEvade(y), label='from evade params')
        plt.plot(y, np.array([self._straightV(y) for y in y_straight]), label='from full pot')
        plt.legend()
        plt.show()

    def runSinglePoint(self, index, allowSkip = False, silence = False):
        self._extractValues(index)
        if self._evadeBounce == -2:
            if not silence:
                print(f'Skipping {index}, stable')
            return self._evadeBounce
        if self._evadeBounce == -6:
            if not silence:
                print(f'No EWV found for index {index}')
            return self._evadeBounce
        if self._evadeBounce == -7:
            if not silence:
                print(f'Tests failed for index {index}, falling back to evade.')
            return self._evadeBounce
        if allowSkip and self._evadeBounce <= 390:
            if not silence: 
                print(f'Skipping {index}, evade bounce is already {self._evadeBounce}')
            return self._evadeBounce
        if allowSkip and self._evadeBounce > 1e6:
            if not silence:
                print(f'Skipping {index}, evade bounce is very large {self._evadeBounce}')
            return self._evadeBounce
        if not silence:
            print(f'Running {index}, with {sum(self._relevantFields)} fields')    
        cosmoResult = self._solveCosmo(silence=silence)
        if cosmoResult is None:
            print('Cosmo failed to run, falling back to evade bounce.')
            return self._evadeBounce
        if self._evadeBounce < cosmoResult.action:
            print('Cosmo bounce was larger than evade, which should not happen. Falling back to evade.')
            return self._evadeBounce
        return cosmoResult.action

    def run(self, outPath):
        allIndices = np.unique(self._outputDf['index'].to_numpy())
        resultDf = self._outputDf.copy(deep=True)
        resultDf['cosmoBounce'] = -1
        progress = 0
        for progress, index in enumerate(allIndices):
            resultDf.loc[resultDf['index']==index, 'cosmoBounce'] = self.runSinglePoint(index, allowSkip = True)
            print(f'{progress}/{len(allIndices)}')
        resultDf.to_csv(outPath, sep='\t')

    @staticmethod
    def findAffectedParameterPoints(resultCsv):
        resultDf = pd.read_csv(resultCsv, sep='\t')
        allIndices = np.unique(resultDf['index'].to_numpy())
        foundIndices = []
        differences = []
        for index in allIndices:
            targetRows = resultDf[resultDf['index'] == index]
            targetRows = targetRows[targetRows['B'] >= 0]
            if len(targetRows) == 0:
                continue
            evadeBounce = targetRows['B'].min()
            cosmoBounce = targetRows['cosmoBounce'].values[0]
            if evadeBounce > 440 and cosmoBounce < 390:
                foundIndices.append(index)
                differences.append(evadeBounce-cosmoBounce)
        return foundIndices, differences

    def showWorstCase(self, resultCsv):
        foundIndices, differences = self.findAffectedParameterPoints(resultCsv)
        worstIndex = foundIndices[np.argmax(differences)]
        self.solveAndPlot(worstIndex)

# each process is calling this function on his own
# and since it is cached every process then has its own solver object
# without always creating new solvers
@lru_cache()
def _getSolver(model, inputCsv, outputCsv):
    return CosmoSolver(model, inputCsv, outputCsv)

def _worker_function(index, model, inputCsv, outputCsv, nIndices, worker, progress, totalTime, lock, silence):
    solver = _getSolver(model, inputCsv, outputCsv)
    start = time.time()
    action = solver.runSinglePoint(index, allowSkip = True, silence = silence)
    runtime = time.time() - start
    with lock:
        progress.value += 1
        totalTime.value += runtime
        print(f'{progress.value}/{nIndices}, estimated {str(timedelta(seconds=totalTime.value/worker/progress.value*(nIndices-progress.value))).split(".")[0]} remaining')
    return action

def runWithMP(model, inputCsv, outputCsv, resultCsv, worker = os.cpu_count(), silence = True):
    outputDf = pd.read_csv(outputCsv, sep='\t')
    allIndices = np.unique(outputDf['index'].to_numpy())
    # shuffle to avoid clumps of skipped parameter points (smoother time estimation)
    np.random.shuffle(allIndices)
    # for progress tracking
    manager = multiprocessing.Manager()
    progress = manager.Value('i', 0)
    totalTime = manager.Value('f', 0)
    lock = manager.Lock()
    # run
    start = time.time()
    with multiprocessing.Pool(worker, initargs=progress) as p:
        inputGenerator = ((allIndices[i], model, inputCsv, outputCsv, len(allIndices), worker, progress, totalTime, lock, silence) for i in range(len(allIndices)))
        result = p.starmap_async(_worker_function, inputGenerator)
        result.wait()
    result = result.get()
    # save to file
    resultDf = outputDf.copy(deep=True)
    resultDf['cosmoBounce'] = -1
    for i, index in enumerate(allIndices):
        resultDf.loc[resultDf['index']==index, 'cosmoBounce'] = result[i]
    resultDf.to_csv(resultCsv, sep='\t')
    print(f'finished in {time.time()-start}')
