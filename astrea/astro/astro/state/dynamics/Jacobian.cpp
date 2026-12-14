#include "Jacobian.hpp"
#include <astro/state/dynamics/Jacobian.hpp>

#include <stdexcept>

#include <astro/state/dynamics/Covariance.hpp>
#include <astro/state/dynamics/CovarianceRate.hpp>
#include <astro/state/dynamics/StateTransitionMatrix.hpp>
#include <astro/state/dynamics/StateTransitionMatrixRate.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>

namespace astrea {
namespace astro {

std::ostream& operator<<(std::ostream& os, const Jacobian& jacobian)
{
    std::visit([&os](const auto& x) { os << x; }, jacobian._jacobian);
    return os;
}

bool Jacobian::operator==(const Jacobian& other) const
{
    if (_jacobian.index() != other._jacobian.index()) [[unlikely]] { return false; }
    return std::visit(
        [&](const auto& x) -> bool {
            using T       = std::remove_cvref_t<decltype(x)>;
            const auto& y = std::get<T>(other._jacobian);
            return x == y;
        },
        _jacobian
    );
}

Jacobian Jacobian::operator+(const Jacobian& other) const
{
    return std::visit(
        [&](const auto& x) -> Jacobian {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._jacobian)) {
                throw std::runtime_error("Cannot perform operations on Jacobians from different element sets.");
            }
            return x + std::get<T>(other._jacobian);
        },
        _jacobian
    );
}

Jacobian& Jacobian::operator+=(const Jacobian& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._jacobian)) {
                throw std::runtime_error("Cannot perform operations on Jacobians from different element sets.");
            }
            x += std::get<T>(other._jacobian);
        },
        _jacobian
    );
    return *this;
}

Jacobian Jacobian::operator-(const Jacobian& other) const
{
    return std::visit(
        [&](const auto& x) -> Jacobian {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._jacobian)) {
                throw std::runtime_error("Cannot perform operations on Jacobians from different element sets.");
            }
            return x - std::get<T>(other._jacobian);
        },
        _jacobian
    );
}

Jacobian& Jacobian::operator-=(const Jacobian& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._jacobian)) {
                throw std::runtime_error("Cannot perform operations on Jacobians from different element sets.");
            }
            x -= std::get<T>(other._jacobian);
        },
        _jacobian
    );
    return *this;
}

Jacobian Jacobian::operator*(const Unitless& multiplier) const
{
    return std::visit([&](const auto& x) -> Jacobian { return x * multiplier; }, _jacobian);
}

Jacobian& Jacobian::operator*=(const Unitless& multiplier)
{
    std::visit([&](auto& x) { x *= multiplier; }, _jacobian);
    return *this;
}

Jacobian Jacobian::operator/(const Unitless& divisor) const
{
    return std::visit([&](const auto& x) -> Jacobian { return x / divisor; }, _jacobian);
}

Jacobian& Jacobian::operator/=(const Unitless& divisor)
{
    std::visit([&](auto& x) { x /= divisor; }, _jacobian);
    return *this;
}

StateTransitionMatrixRate Jacobian::operator*(const StateTransitionMatrix& stmContainer) const
{
    return std::visit(
        [&](const auto& jac, const auto& stm) -> StateTransitionMatrixRate {
            using JacobianT = std::remove_cvref_t<decltype(jac)>;
            using StmT      = std::remove_cvref_t<decltype(stm)>;
            using JacStateT = typename JacobianT::StateType;
            using StmStateT = typename StmT::StateType;

            static constexpr auto jacFrame = JacobianT::frame;
            static constexpr auto stmFrame = StmT::frame;

            if constexpr (!equivalent(jacFrame, stmFrame)) {
                throw std::runtime_error("Cannot multiply Jacobian and STM from different frames.");
            }
            if constexpr (!std::is_same_v<JacStateT, StmStateT>) {
                throw std::runtime_error("Cannot multiply Jacobian and STM from different element sets.");
            }

            if constexpr (std::is_same_v<JacStateT, Cartesian<jacFrame>> && std::is_same_v<StmStateT, Cartesian<stmFrame>>) {
                return CartesianStmRate<jacFrame>(jac.force_to_element_matrix() * stm.force_to_element_matrix());
            }
            else if constexpr (std::is_same_v<JacStateT, Keplerian<jacFrame>> && std::is_same_v<StmStateT, Keplerian<stmFrame>>) {
                return KeplerianStmRate<jacFrame>(jac.force_to_element_matrix() * stm.force_to_element_matrix());
            }
            else if constexpr (std::is_same_v<JacStateT, Equinoctial<jacFrame>> && std::is_same_v<StmStateT, Equinoctial<stmFrame>>) {
                return EquinoctialStmRate<jacFrame>(jac.force_to_element_matrix() * stm.force_to_element_matrix());
            }
        },
        _jacobian,
        stmContainer.extract()
    );
}

std::vector<double> Jacobian::force_to_double_vector() const
{
    return std::visit([&](const auto& x) -> std::vector<double> { return x.force_to_double_vector(); }, _jacobian);
}

const Jacobian::VariantType& Jacobian::extract() const { return _jacobian; }

Jacobian::VariantType& Jacobian::extract() { return _jacobian; }

} // namespace astro
} // namespace astrea
