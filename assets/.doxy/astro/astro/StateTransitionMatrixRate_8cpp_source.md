

# File StateTransitionMatrixRate.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**dynamics**](dir_4e88cb67f7603239f452bda8b6a29bc7.md) **>** [**StateTransitionMatrixRate.cpp**](StateTransitionMatrixRate_8cpp.md)

[Go to the documentation of this file](StateTransitionMatrixRate_8cpp.md)


```C++
#include <astro/state/dynamics/StateTransitionMatrixRate.hpp>

#include <stdexcept>

#include <astro/state/dynamics/StateTransitionMatrix.hpp>

namespace astrea {
namespace astro {

std::ostream& operator<<(std::ostream& os, const StateTransitionMatrixRate& stmRate)
{
    std::visit([&os](const auto& x) { os << x; }, stmRate._stmRate);
    return os;
}

bool StateTransitionMatrixRate::operator==(const StateTransitionMatrixRate& other) const
{
    if (_stmRate.index() != other._stmRate.index()) [[unlikely]] { return false; }
    return std::visit(
        [&](const auto& x) -> bool {
            using T       = std::remove_cvref_t<decltype(x)>;
            const auto& y = std::get<T>(other._stmRate);
            return x == y;
        },
        _stmRate
    );
}

StateTransitionMatrixRate StateTransitionMatrixRate::operator+(const StateTransitionMatrixRate& other) const
{
    return std::visit(
        [&](const auto& x) -> StateTransitionMatrixRate {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._stmRate)) {
                throw std::runtime_error("Cannot perform operations on STM rates from different element sets.");
            }
            return x + std::get<T>(other._stmRate);
        },
        _stmRate
    );
}

StateTransitionMatrixRate& StateTransitionMatrixRate::operator+=(const StateTransitionMatrixRate& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._stmRate)) {
                throw std::runtime_error("Cannot perform operations on STM rates from different element sets.");
            }
            x += std::get<T>(other._stmRate);
        },
        _stmRate
    );
    return *this;
}

StateTransitionMatrixRate StateTransitionMatrixRate::operator-(const StateTransitionMatrixRate& other) const
{
    return std::visit(
        [&](const auto& x) -> StateTransitionMatrixRate {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._stmRate)) {
                throw std::runtime_error("Cannot perform operations on STM rates from different element sets.");
            }
            return x - std::get<T>(other._stmRate);
        },
        _stmRate
    );
}

StateTransitionMatrixRate& StateTransitionMatrixRate::operator-=(const StateTransitionMatrixRate& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._stmRate)) {
                throw std::runtime_error("Cannot perform operations on STM rates from different element sets.");
            }
            x -= std::get<T>(other._stmRate);
        },
        _stmRate
    );
    return *this;
}

StateTransitionMatrixRate StateTransitionMatrixRate::operator*(const Unitless& multiplier) const
{
    return std::visit([&](const auto& x) -> StateTransitionMatrixRate { return x * multiplier; }, _stmRate);
}

StateTransitionMatrixRate& StateTransitionMatrixRate::operator*=(const Unitless& multiplier)
{
    std::visit([&](auto& x) { x *= multiplier; }, _stmRate);
    return *this;
}

StateTransitionMatrixRate StateTransitionMatrixRate::operator/(const Unitless& divisor) const
{
    return std::visit([&](const auto& x) -> StateTransitionMatrixRate { return x / divisor; }, _stmRate);
}

StateTransitionMatrixRate& StateTransitionMatrixRate::operator/=(const Unitless& divisor)
{
    std::visit([&](auto& x) { x /= divisor; }, _stmRate);
    return *this;
}

StateTransitionMatrix StateTransitionMatrixRate::operator*(const Time& dt) const
{
    return std::visit(
        [&](const auto& x) -> StateTransitionMatrix {
            using StmRateType = std::remove_cvref_t<decltype(x)>;
            using StateType   = typename StmRateType::StateType;

            if constexpr (std::is_same_v<StateType, Cartesian<StmRateType::frame>>) {
                return CartesianStm<StmRateType::frame>(x * dt);
            }
            else if constexpr (std::is_same_v<StateType, Keplerian<StmRateType::frame>>) {
                return KeplerianStm<StmRateType::frame>(x * dt);
            }
            else if constexpr (std::is_same_v<StateType, Equinoctial<StmRateType::frame>>) {
                return EquinoctialStm<StmRateType::frame>(x * dt);
            }
            else {
                throw std::runtime_error("Unsupported state type for StateTransitionMatrixRate multiplication.");
            }
        },
        _stmRate
    );
}

std::vector<double> StateTransitionMatrixRate::force_to_double_vector() const
{
    return std::visit([&](const auto& x) -> std::vector<double> { return x.force_to_double_vector(); }, _stmRate);
}

const StateTransitionMatrixRate::VariantType& StateTransitionMatrixRate::extract() const { return _stmRate; }

StateTransitionMatrixRate::VariantType& StateTransitionMatrixRate::extract() { return _stmRate; }

StateTransitionMatrix operator*(const Time& dt, const StateTransitionMatrixRate& stmRate) { return stmRate * dt; }

} // namespace astro
} // namespace astrea
```


