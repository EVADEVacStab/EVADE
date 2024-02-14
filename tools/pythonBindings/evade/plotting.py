import numpy as _np
import matplotlib.pyplot as _plt
from . import _util

def _plotDistance(x, y, label, vacuumType):
    _plt.plot(x, _np.sum(_np.square(y), axis=-1), label=label)
    _plt.xlabel('rho')
    _plt.ylabel(f'distance to {vacuumType} vacuum')

def _plotVevs(result: _util.SolverResult, model, label):
    for i, index in enumerate(result.indices):
        _plt.plot(result.rho, result.phi[:,i], label=f'{label}_{model.fieldNames[index]}')
    _plt.xlabel('rho')
    _plt.ylabel('phi_i')

def _plotPotentialOnPath(result: _util.SolverResult, model, label):
    relevantFields = _util.indicesToRelevant(result.indices, len(model.fieldNames))
    _plt.plot(result.rho, [model.V(result.parameters, _util.nonZeroToFull(phi, relevantFields)) for phi in result.phi], label=label)
    _plt.hlines([model.V(result.parameters, _util.nonZeroToFull(result.trueVacuum, relevantFields))], 0, result.rho[-1], label='true vacuum', colors=['gray'])
    _plt.hlines([model.V(result.parameters, _util.nonZeroToFull(result.falseVacuum, relevantFields))], 0, result.rho[-1], label='false vacuum', colors=['gray'])
    _plt.xlabel('rho')
    _plt.ylabel('V')

def plot(results: list[_util.SolverResult], labels: list[str], model):
    _plt.figure()
    _plt.title('distance to true vacuum')
    for i, result in enumerate(results):
        _plotDistance(result.rho, result.phi - result.trueVacuum, labels[i], 'true')
    _plt.legend()

    _plt.figure()
    _plt.title('distance to false vacuum')
    for i, result in enumerate(results):
        _plotDistance(result.rho, result.phi - result.falseVacuum, labels[i], 'false')
    _plt.legend()

    _plt.figure()
    _plt.title('field values along path')
    for i, result in enumerate(results):
        _plotVevs(result, model, labels[i])
    _plt.legend()

    _plt.figure()
    _plt.title('potential along path')
    for i, result in enumerate(results):
        _plotPotentialOnPath(result, model, labels[i])
    _plt.legend()

    _plt.show()

    