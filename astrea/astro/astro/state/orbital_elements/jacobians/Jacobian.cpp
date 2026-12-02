#include <astro/state/orbital_elements/jacobians/Jacobian.hpp>

#include <stdexcept>

#include <astro/state/orbital_elements/stms/StateTransitionMatrix.hpp>
#include <astro/state/orbital_elements/stms/StateTransitionMatrixRate.hpp>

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

StateTransitionMatrixRate Jacobian::operator*(const StateTransitionMatrix& stm) const
{
    return std::visit(
        [&](const auto& j) -> StateTransitionMatrixRate {
            using J = std::remove_cvref_t<decltype(j)>;

            if constexpr (std::is_same_v<J, CartesianJacobian<J::frame>>) {
                using S = CartesianStm<J::frame>;
                if (!std::holds_alternative<S>(stm.extract())) {
                    throw std::runtime_error("Cannot multiply Jacobian and STM from different element sets.");
                }
                const auto& s = std::get<S>(stm.extract());
                return CartesianJacobian<J::frame>(j.force_to_element_matrix() * s.force_to_element_matrix());
            }
            else if constexpr (std::is_same_v<J, KeplerianJacobian<J::frame>>) {
                using S = KeplerianStm<J::frame>;
                if (!std::holds_alternative<S>(stm.extract())) {
                    throw std::runtime_error("Cannot multiply Jacobian and STM from different element sets.");
                }
                const auto& s = std::get<S>(stm.extract());
                return KeplerianJacobian<J::frame>(j.force_to_element_matrix() * s.force_to_element_matrix());
            }
            else {
                using S = EquinoctialStm<J::frame>;
                if (!std::holds_alternative<S>(stm.extract())) {
                    throw std::runtime_error("Cannot multiply Jacobian and STM from different element sets.");
                }
                const auto& s = std::get<S>(stm.extract());
                return EquinoctialJacobian<J::frame>(j.force_to_element_matrix() * s.force_to_element_matrix());
            }
        },
        _jacobian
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
