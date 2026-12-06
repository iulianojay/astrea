#include <astro/state/dynamics/StateTransitionMatrix.hpp>

#include <stdexcept>

#include <astro/frames/definitions/primary_frame.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/equations_of_motion/EquationsOfMotion.hpp>
#include <astro/state/State.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>
#include <type_traits>

namespace astrea {
namespace astro {

StateTransitionMatrix StateTransitionMatrix::identity(const State& state)
{
    std::visit(
        [&](const auto& elements) -> StateTransitionMatrix {
            using StateT = std::remove_cvref_t<decltype(elements)>;
            if constexpr (std::is_same_v<StateT, Cartesian<StateT::frame>>) {
                return StateTransitionMatrix(CartesianStm<StateT::frame>::identity());
            }
            else if constexpr (std::is_same_v<StateT, Keplerian<StateT::frame>>) {
                return StateTransitionMatrix(KeplerianStm<StateT::frame>::identity());
            }
            else if constexpr (std::is_same_v<StateT, Equinoctial<StateT::frame>>) {
                return StateTransitionMatrix(EquinoctialStm<StateT::frame>::identity());
            }
            else {
                throw std::runtime_error("Unsupported state type for initializing StateTransitionMatrix.");
            }
        },
        state.get_elements().extract()
    );
}

std::ostream& operator<<(std::ostream& os, const StateTransitionMatrix& stm)
{
    std::visit([&os](const auto& x) { os << x; }, stm._stm);
    return os;
}

bool StateTransitionMatrix::operator==(const StateTransitionMatrix& other) const
{
    if (_stm.index() != other._stm.index()) [[unlikely]] { return false; }
    return std::visit(
        [&](const auto& x) -> bool {
            using T       = std::remove_cvref_t<decltype(x)>;
            const auto& y = std::get<T>(other._stm);
            return x == y;
        },
        _stm
    );
}

StateTransitionMatrix StateTransitionMatrix::operator+(const StateTransitionMatrix& other) const
{
    return std::visit(
        [&](const auto& x) -> StateTransitionMatrix {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._stm)) {
                throw std::runtime_error("Cannot perform operations on STMs from different element sets.");
            }
            return x + std::get<T>(other._stm);
        },
        _stm
    );
}

StateTransitionMatrix& StateTransitionMatrix::operator+=(const StateTransitionMatrix& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._stm)) {
                throw std::runtime_error("Cannot perform operations on STMs from different element sets.");
            }
            x += std::get<T>(other._stm);
        },
        _stm
    );
    return *this;
}

StateTransitionMatrix StateTransitionMatrix::operator-(const StateTransitionMatrix& other) const
{
    return std::visit(
        [&](const auto& x) -> StateTransitionMatrix {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._stm)) {
                throw std::runtime_error("Cannot perform operations on STMs from different element sets.");
            }
            return x - std::get<T>(other._stm);
        },
        _stm
    );
}

StateTransitionMatrix& StateTransitionMatrix::operator-=(const StateTransitionMatrix& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._stm)) {
                throw std::runtime_error("Cannot perform operations on STMs from different element sets.");
            }
            x -= std::get<T>(other._stm);
        },
        _stm
    );
    return *this;
}

StateTransitionMatrix StateTransitionMatrix::operator*(const Unitless& multiplier) const
{
    return std::visit([&](const auto& x) -> StateTransitionMatrix { return x * multiplier; }, _stm);
}

StateTransitionMatrix& StateTransitionMatrix::operator*=(const Unitless& multiplier)
{
    std::visit([&](auto& x) { x *= multiplier; }, _stm);
    return *this;
}

StateTransitionMatrix StateTransitionMatrix::operator/(const Unitless& divisor) const
{
    return std::visit([&](const auto& x) -> StateTransitionMatrix { return x / divisor; }, _stm);
}

StateTransitionMatrix& StateTransitionMatrix::operator/=(const Unitless& divisor)
{
    std::visit([&](auto& x) { x /= divisor; }, _stm);
    return *this;
}

OrbitalElements StateTransitionMatrix::operator*(const OrbitalElements& deltaState) const
{
    return std::visit(
        [&](const auto& stm) -> OrbitalElements {
            using StmT = std::remove_cvref_t<decltype(stm)>;

            if constexpr (std::is_same_v<StmT, CartesianStm<StmT::frame>>) {
                using ElemT = Cartesian<StmT::frame>;
                if (!std::holds_alternative<ElemT>(deltaState.extract())) {
                    throw std::runtime_error("Cannot multiply STM and state delta from different element sets.");
                }
                const auto& dx = std::get<ElemT>(deltaState.extract());
                return ElemT(stm.force_to_element_matrix() * dx.force_to_element_array());
            }
            else if constexpr (std::is_same_v<StmT, KeplerianStm<StmT::frame>>) {
                using ElemT = Keplerian<StmT::frame>;
                if (!std::holds_alternative<ElemT>(deltaState.extract())) {
                    throw std::runtime_error("Cannot multiply STM and state delta from different element sets.");
                }
                const auto& dx = std::get<ElemT>(deltaState.extract());
                return ElemT(stm.force_to_element_matrix() * dx.force_to_element_array());
            }
            else {
                using ElemT = Equinoctial<StmT::frame>;
                if (!std::holds_alternative<ElemT>(deltaState.extract())) {
                    throw std::runtime_error("Cannot multiply STM and state delta from different element sets.");
                }
                const auto& dx = std::get<ElemT>(deltaState.extract());
                return ElemT(stm.force_to_element_matrix() * dx.force_to_element_array());
            }
        },
        _stm
    );
}

std::vector<double> StateTransitionMatrix::force_to_double_vector() const
{
    return std::visit([&](const auto& x) -> std::vector<double> { return x.force_to_double_vector(); }, _stm);
}

const StateTransitionMatrix::VariantType& StateTransitionMatrix::extract() const { return _stm; }

StateTransitionMatrix::VariantType& StateTransitionMatrix::extract() { return _stm; }

} // namespace astro
} // namespace astrea