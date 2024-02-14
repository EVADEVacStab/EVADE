import evade
# optional import, requires tensorflow
import evade.nn

# choose model
model = evade.models.MSSM
# optionally add the tensorflow model file
tfModel = evade.nn.models.MSSM

# set paths to evade input/output and where to save results
evadeInputCsv = './mh125tri.in'
evadeOutputCsv =  './mh125tri.tsv'
resultCsv = './mh125triCosmo.tsv'

# create solver
# tfModel is optional but needed to show the result of the three different bounce calculation methods
solver = evade.cosmo.CosmoSolver(model, evadeInputCsv, evadeOutputCsv, tfModel=tfModel)

# test on a single parameter point
# this will run both path deformation and straight path approximation
index = '1094_mu_3979.5918_a_-857.1429.dat.fh-001'
solver.solveSingleAndPlot(index)

# run over all points in the evade in-/output csv with multiprocessing
# uses all cpu cores by default
# for each parameter point only the most dangerous minimum according to evade will be looked at
evade.cosmo.runWithMP(model, evadeInputCsv, evadeOutputCsv, resultCsv)

# show results for parameter point with biggest difference between straight path and path deformation
solver.showWorstCase(resultCsv)
