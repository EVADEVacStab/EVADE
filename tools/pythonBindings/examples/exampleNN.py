import evade
import evade.nn
import time

# model definitions can be changed here
modelConfig = './config.yaml'

# set paths to evade input/output files
inputCsv = './mh125tri.in'
outputCsv =  './mh125tri.tsv'

# choose model
model = evade.models.MSSM
tfModel = evade.nn.models.MSSM

# run on a single parameter point
# long lived example
index = '989_mu_2959.1837_a_-1346.9388.dat.fh-001'
# short lived example
index = '2366_mu_-1734.6939_a_5510.2041.dat.fh-001'

# run cosmo
cosmoSolver = evade.cosmo.CosmoSolver(model, inputCsv, outputCsv, tfModel=tfModel)
start = time.time()
cosmoResult = cosmoSolver.solveSingle(index)
cosmoTime = time.time()-start

# run nn
nnSolver = evade.nn.NNSolver(model, tfModel, inputCsv, outputCsv, modelConfig)
start = time.time()
nnResult = nnSolver.solveSingle(index, 1000, cosmoResult.rho[-1], allFields = False)
nnTime = time.time()-start

print(f'model time: {nnTime}')
print(f'cosmo time: {cosmoTime}')

print(f'evade bounce: {nnResult.evadeBounce}')
print(f'cosmo bounce: {cosmoResult.cosmoBounce}')

print(f'model bounces: {nnResult.bounces}')
print(f'cosmo bounces: {cosmoResult.bounces}')

print(f'model bounce loss: {nnResult.bouncesLoss}')
print(f'cosmo bounce loss: {cosmoResult.bouncesLoss}')

evade.plotting.plot([nnResult, cosmoResult], ['nn', 'cosmo'], model)
