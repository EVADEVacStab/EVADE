#ifndef UTILITIES_H
#define UTILITIES_H

#include <vector>
#include <complex>

/**
 * Checks if the given vector is real
 * @param  vec Input vektor.
 * @return     real or not
 */
bool is_real_vector(std::vector<std::complex<double> > vec);

std::vector<double> real_part(std::vector<std::complex<double> > vec);

void normalize(std::vector<double>& vec);

#endif
