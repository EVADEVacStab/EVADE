import evade
import evadeCosmo

# choose model
model = evade.MSSM

# set paths to evade input/output and where to save results
inputCsv = 'path/to/evade/input.tsv'
outputCsv =  'path/to/evade/output.tsv'
resultCsv = 'path/for/result.tsv'

# test on single parameter point
index = 'indexInCsv'
solver = evadeCosmo.CosmoSolver(model, inputCsv, outputCsv)
solver.solveAndPlot(index)

# run over all points in csv with multiprocessing
# for each parameter point only the most dangerous minimum according to evade will be looked at
evadeCosmo.runWithMP(model, inputCsv, outputCsv, resultCsv)

# show results for parameter point with biggest difference between straight path and path deformation
solver.showWorstCase(resultCsv)
