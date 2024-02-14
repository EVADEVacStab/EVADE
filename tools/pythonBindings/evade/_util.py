import numpy as _np
import pandas as _pd
from typing import NamedTuple as _NamedTuple

class ExtractIndexResult(_NamedTuple):
    parameters: _np.ndarray
    initVevs: _np.ndarray
    targetVevs: _np.ndarray
    relevantFields: _np.ndarray
    initPot: float
    targetPot: float
    evadeBounce: float

class SolverResult(_NamedTuple):
    rho: _np.ndarray
    phi: _np.ndarray
    evadeBounce: float
    bounces: _np.ndarray | None
    bouncesLoss: float | None
    cosmoBounce: float | None
    trueVacuum: _np.ndarray
    falseVacuum: _np.ndarray
    indices: _np.ndarray
    parameters: _np.ndarray

class ExtractionError(Exception):
    pass

class StableError(Exception):
    pass

def extractIndex(model, inputDf: _pd.DataFrame, outputDf: _pd.DataFrame, index, TeV=True):
    # extract relevant row from dfs
    inRow = inputDf[inputDf['index'] == index]
    outRows = outputDf[outputDf['index'] == index]

    # check if index exists
    if inRow.empty or outRows.empty:
        raise ExtractionError('Index not found in dataframe')

    # check if EWV exists
    ewvRow = outRows[outRows['B'] == -2]
    if len(ewvRow) == 0:
        raise ExtractionError('No EWV found for index')

    # get bounce and check stable
    evadeBounce = outRows[outRows['B'] >= 0]['B'].min()
    targetRow = outRows[outRows['B'] == evadeBounce]
    if len(targetRow) == 0:
        raise StableError('Parameter point is stable')
    
    # get model parameters
    parameters = _np.squeeze(_np.array([inRow[key] for key in model.parameterNames], dtype=_np.float32))
    # convert GeV to TeV
    if TeV:
        parameters *= 1e-3**_np.array(model.parameterMassDims, dtype=_np.float32)
    
    # get potential
    initPot = ewvRow['V'].values[0]
    targetPot = targetRow['V'].values[0]
    if TeV:
        initPot *= 1e-12
        targetPot *= 1e-12

    # get vevs
    initVevs = _np.array([ewvRow[fieldName].values[0] for fieldName in model.fieldNames])
    targetVevs = _np.array([targetRow[fieldName].values[0] for fieldName in model.fieldNames])
    if TeV:
        initVevs *= 1e-3
        targetVevs *= 1e-3

    # check that everything is consistent between evade and potentials defined here
    atol=1e-6
    if not _np.allclose(initVevs, model.initialVacuum(parameters), atol=atol):
        raise ExtractionError(f'EWV vevs do not match {initVevs} vs {model.initialVacuum(parameters)}')
    if not _np.isclose(model.V(parameters, initVevs), initPot, atol=atol):
        raise ExtractionError(f'EWV potential value does not match {model.V(parameters, initVevs)} vs {initPot}')
    if not _np.isclose(model.V(parameters, targetVevs), targetPot, atol=atol):
        raise ExtractionError(f'True vacuum potential value does not match {model.V(parameters, targetVevs)} vs {targetPot}')
    if not model.V(parameters, targetVevs) < model.V(parameters, initVevs):
        raise ExtractionError(f'True vacuum is not lower than EWV {model.V(parameters, targetVevs)} vs {model.V(parameters, initVevs)}')

    # find non zero fields
    relevantFields = _np.array([initVevs[i] != 0 or targetVevs[i] != 0 for i in range(len(initVevs))])

    return ExtractIndexResult(
        parameters=parameters,
        initVevs=initVevs,
        targetVevs=targetVevs,
        relevantFields=relevantFields,
        initPot=initPot,
        targetPot=targetPot,
        evadeBounce=evadeBounce
    )

def nonZeroToFull(nonZeroFields, relevantFields):
        fullFields = _np.zeros(len(relevantFields))
        fullFields[relevantFields] = nonZeroFields
        return fullFields

def indicesToRelevant(indices, nFields):
    relevantFields = _np.full(nFields, False)
    relevantFields[indices] = True
    return relevantFields