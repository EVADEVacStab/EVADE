#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H
/** @file */
#include <vector>
#include <map>
#include <iosfwd>

/**
 * Class representing a polynomial.
 * This is simple wrapper for a map, indexed by a vector of unsigned with a double value.
 * The vector specifies the powers of the variables in order and the double is the coefficient for that term.
 * For example `polynomial[{0,1,2}]=2.` corresponds to a term \f$ 2 x_1 x_2^2\f$ in the polynomial.
 */
class Polynomial {
  struct KeyCompare
  {
    bool operator()(
      const std::vector<unsigned>& a,
      const std::vector<unsigned>& b);
  };
  std::map<std::vector<unsigned>, double, KeyCompare> data_;
public:
  using value_type     = decltype(data_)::value_type;
  using key_type       = decltype(data_)::key_type;
  using iterator       = decltype(data_)::iterator;
  using const_iterator = decltype(data_)::const_iterator;

  double& operator[](const key_type& key);
  double& operator[](key_type&& key);
  double& at(const key_type& key);

  iterator begin() noexcept;
  const_iterator begin() const noexcept;
  iterator end() noexcept;
  const_iterator end() const noexcept;

  size_t size() const noexcept;

  size_t VarCount() const noexcept;

  /**
   * Remove all terms from this Polynomial that vanish if the given variables are zero.
   * @param  varIsZero true if the corresponding variable is zero
   */
  void SetVariablesToZero(const std::vector<bool>& varIsZero);

  /**
   * Derivate this Polynomial by the variable var.
   * @param var index of the variable to derivate by
   */
  void DerivateBy(size_t var);

  std::string ToString(const std::vector<std::string>& varnames = {},
                       int                             precision = 6,
                       const std::string&              exponentiator = "^") const;
};

/**
 * Calculates the divergence of a polynomial with respect to all non-zero variables.
 * @param  poly      the Polynomial to derivate
 * @param  varIsZero true if the corresponding variable is zero
 * @return           a vector of derivative Polynomials
 */
std::vector<Polynomial> DivergenceForNonZero(const Polynomial&        poly,
                                             const std::vector<bool>& varIsZero);

/** @relates Polynomial
 * Checks whether the given term of a Polynomial is zero provided a list of variables that are zero.
 * Is true if and only if at least one of the zero variables has non-zero power in the term.
 * @param  term      the term to check
 * @param  varIsZero true if the corresponding variable is zero
 * @return           is the term zero
 */
bool TermIsZero(const Polynomial::value_type& term,
                const std::vector<bool>&      varIsZero);

/** @relates Polynomial
 * Takes the derivative of a single term of a polynomial.
 * @param  term the term to derivate
 * @param  var  index of the variable to derivate by
 * @return      the derivative of the term
 */
Polynomial::value_type DerivateTermBy(const Polynomial::value_type& term,
                                      size_t                        var);

/** @relates Polynomial
 * Stream operator to print a Polynomial.
 * @param os  the target stream
 * @param obj the FieldspacePoint to print
 * @return    the target stream
 */
std::ostream& operator<<(std::ostream&     os,
                         const Polynomial& obj);

#endif
