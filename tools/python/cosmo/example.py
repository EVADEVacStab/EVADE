import evade
import evadeCosmo

inputCsv = 'path/to/evade/input'
outputCsv =  'path/to/evade/output'
resultCsv = 'path/for/result'
solver = evadeCosmo.runWithMP(evade.MSSM, inputCsv, outputCsv, resultCsv)
