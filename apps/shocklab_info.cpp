#include "shocklab/euler/state.hpp"

#include <iostream>
#include <vector>

int main() {
  using shocklab::euler::Primitive;
  using shocklab::euler::State;

  std::vector<State> states;
  for (int i = 0; i < 100; ++i) {
    const Primitive primitive = (i < 50)
        ? Primitive{1.0, 0.0, 1.0}
        : Primitive{0.125, 0.0, 0.1};
    states.push_back(shocklab::euler::from_primitive(primitive));
  }

  const auto next = shocklab::euler::advance_periodic(states, 0.01, 1.0e-4);

  std::cout << "ShockLab-X scaffold\n";
  std::cout << "cells = " << next.size() << "\n";
  std::cout << "rho[0] = " << next.front().density << "\n";
  std::cout << "rho[last] = " << next.back().density << "\n";
  return 0;
}
