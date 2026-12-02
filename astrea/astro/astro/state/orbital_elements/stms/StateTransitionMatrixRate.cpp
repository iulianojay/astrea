#include <astro/state/orbital_elements/stms/StateTransitionMatrixRate.hpp>

#include <stdexcept>

#include <astro/state/orbital_elements/stms/StateTransitionMatrix.hpp>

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
            using T = std::remove_cvref_t<decltype(x)>;
            if constexpr (std::is_same_v<T, CartesianJacobian<T::frame>>) { return CartesianStm<T::frame>(x * dt); }
            else if constexpr (std::is_same_v<T, KeplerianJacobian<T::frame>>) {
                return KeplerianStm<T::frame>(x * dt);
            }
            else {
                return EquinoctialStm<T::frame>(x * dt);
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
