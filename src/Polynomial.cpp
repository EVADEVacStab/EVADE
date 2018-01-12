#include "EVADE/Polynomial.hpp"

#include "Approx.hpp"
#include <cassert>
#include <numeric>
#include <functional>

void Polynomial::SetVariablesToZero(const std::vector<bool>& zeroVars) {
  for (auto it = data_.begin(); it != data_.end(); ) {
    if (TermIsZero(*it, zeroVars)) {
      it = data_.erase(it);
    } else {
      ++it;
    }
  }
}



bool TermIsZero(
    const Polynomial::value_type& term,
    const std::vector<bool>&      zeroVars) {
  assert(zeroVars.size() == term.first.size());
  for (size_t i = 0; i != zeroVars.size(); ++i) {
    if (zeroVars[i] && (term.first[i] != 0)) {
      return true;
    }
  }
  return false;
}



Polynomial::value_type DerivateTermBy(
    const Polynomial::value_type& term,
    size_t                        var) {
  Polynomial::key_type newkey = term.first;
  newkey[var] -= 1;
  return {
           newkey, term.second * term.first[var]
  };
}



void Polynomial::DerivateBy(size_t var) {
  decltype(data_)derivative;
  for (auto it = data_.begin(); it != data_.end(); ++it) {
    Polynomial::value_type dTerm = DerivateTermBy(*it, var);
    if (Approx(dTerm.second) != 0.) {
      derivative[dTerm.first] += dTerm.second;
    }
  }
  data_.swap(derivative);
}



std::vector<Polynomial> DivergenceForNonZero(
    const Polynomial&        poly,
    const std::vector<bool>& varIsZero) {
  std::vector<Polynomial> result;
  for (size_t i = 0; i != varIsZero.size(); ++i) {
    if (!varIsZero[i]) {
      result.emplace_back(poly);
      result.back().DerivateBy(i);
      result.back().SetVariablesToZero(varIsZero);
    }
  }
  return result;
}



bool Polynomial::KeyCompare::operator()(
    const std::vector<unsigned>& a,
    const std::vector<unsigned>& b) {
  assert(a.size() == b.size());


  if (std::accumulate(a.begin(), a.end(), 0.) < std::accumulate(b.begin(), b.end(), 0.)) {
    return true;
  }
  return a < b;
}



double& Polynomial::operator[](const key_type& key) {
  return data_[key];
}



double& Polynomial::operator[](key_type&& key) {
  return data_[std::move(key)];
}



double& Polynomial::at(const key_type& key) {
  return data_.at(key);
}



Polynomial::iterator Polynomial::begin() noexcept {
  return data_.begin();
}



Polynomial::const_iterator Polynomial::begin() const noexcept {
  return data_.cbegin();
}



Polynomial::iterator Polynomial::end() noexcept {
  return data_.end();
}



Polynomial::const_iterator Polynomial::end() const noexcept {
  return data_.cend();
}



size_t Polynomial::size() const noexcept {
  return data_.size();
}
