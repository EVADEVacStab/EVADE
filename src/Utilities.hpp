#ifndef UTILITIES_H
#define UTILITIES_H

#include <vector>
#include <complex>

/**
 * Checks if the given vector is real
 * @param  vec Input vektor.
 * @return     real or not
 */
bool IsRealVector(std::vector<std::complex<double> > vec);

std::vector<double> RealPart(std::vector<std::complex<double> > vec);

void Normalize(std::vector<double>& vec);

#endif
