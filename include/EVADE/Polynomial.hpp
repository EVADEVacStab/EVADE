#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H
/** @file */
#include <vector>
#include <map>

/**
 * The representation of a polynomial.
 * This is simple typedef for a map, indexed by a vector of unsigned with a double value.
 * The vector specifies the powers of the variables in order and the double is the coefficient for that term.
 * For example `polynomial[{0,1,2}]=2.` corresponds to a term \f$ 2 x_1 x_2^2\f$ in the polynomial.
 */
using Polynomial = std::map<std::vector<unsigned>, double>;

#endif
