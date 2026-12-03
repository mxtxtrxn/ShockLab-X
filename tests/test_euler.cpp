#include "doctest.h"

#include "shocklab/euler/state.hpp"

#include <array>
#include <cmath>
#include <vector>

namespace {

using shocklab::Scalar;
using shocklab::euler::Primitive;
using shocklab::euler::State;

State make_state(Scalar density, Scalar velocity, Scalar pressure) {
  return shocklab::euler::from_primitive(Primitive{density, velocity, pressure});
}

std::array<Scalar, 3> totals(const std::vector<State>& states, Scalar dx) {
  std::array<Scalar, 3> result{0.0, 0.0, 0.0};
  for (const State& state : states) {
    result[0] += state.density * dx;
    result[1] += state.momentum * dx;
    result[2] += state.energy * dx;
  }
  return result;
}

} // namespace

TEST_CASE("primitive conversion round-trips a uniform state") {
  const State state = make_state(1.0, 0.2, 1.0);
  const auto primitive = shocklab::euler::to_primitive(state);
  CHECK(primitive.density == doctest::Approx(1.0));
  CHECK(primitive.velocity == doctest::Approx(0.2));
  CHECK(primitive.pressure == doctest::Approx(1.0));
}

TEST_CASE("Rusanov flux reduces to physical flux for identical states") {
  const State state = make_state(1.0, 0.1, 1.0);
  const State physical = shocklab::euler::physical_flux(state);
  const State numerical = shocklab::euler::rusanov_flux(state, state);
  CHECK(numerical.density == doctest::Approx(physical.density).epsilon(1.0e-14));
  CHECK(numerical.momentum == doctest::Approx(physical.momentum).epsilon(1.0e-14));
  CHECK(numerical.energy == doctest::Approx(physical.energy).epsilon(1.0e-14));
}

TEST_CASE("periodic update preserves a uniform state") {
  const State state = make_state(1.0, 0.1, 1.0);
  const std::vector<State> states(8, state);
  const auto next = shocklab::euler::advance_periodic(states, 0.1, 1.0e-3);
  for (const State& cell : next) {
    CHECK(cell.density == doctest::Approx(state.density).epsilon(1.0e-14));
    CHECK(cell.momentum == doctest::Approx(state.momentum).epsilon(1.0e-14));
    CHECK(cell.energy == doctest::Approx(state.energy).epsilon(1.0e-14));
  }
}

TEST_CASE("periodic update conserves total mass, momentum, and energy") {
  const std::size_t n = 32;
  const Scalar dx = 1.0 / static_cast<Scalar>(n);
  const Scalar pi = 3.14159265358979323846;
  std::vector<State> states;
  states.reserve(n);
  for (std::size_t i = 0; i < n; ++i) {
    const Scalar x = (static_cast<Scalar>(i) + 0.5) * dx;
    const Scalar density = 1.0 + 0.1 * std::sin(2.0 * pi * x);
    const Scalar velocity = 0.1 * std::sin(4.0 * pi * x);
    const Scalar pressure = 1.0 + 0.05 * std::cos(2.0 * pi * x);
    states.push_back(make_state(density, velocity, pressure));
  }

  const auto before = totals(states, dx);
  std::vector<State> current = states;
  for (int step = 0; step < 20; ++step) {
    current = shocklab::euler::advance_periodic(current, dx, 1.0e-5);
  }
  const auto after = totals(current, dx);

  for (int k = 0; k < 3; ++k) {
    const Scalar scale = std::max(1.0, std::abs(before[static_cast<std::size_t>(k)]));
    CHECK(std::abs(after[static_cast<std::size_t>(k)] - before[static_cast<std::size_t>(k)]) / scale < 1.0e-10);
  }
}

TEST_CASE("one Sod step keeps density and pressure positive") {
  const std::size_t n = 100;
  const Scalar dx = 1.0 / static_cast<Scalar>(n);
  std::vector<State> states;
  states.reserve(n);
  for (std::size_t i = 0; i < n; ++i) {
    if (i < n / 2) {
      states.push_back(make_state(1.0, 0.0, 1.0));
    } else {
      states.push_back(make_state(0.125, 0.0, 0.1));
    }
  }

  const auto next = shocklab::euler::advance_periodic(states, dx, 1.0e-4);
  for (const State& cell : next) {
    const auto primitive = shocklab::euler::to_primitive(cell);
    CHECK(primitive.density > 0.0);
    CHECK(primitive.pressure > 0.0);
  }
}
