#include <astro/state/orbital_elements/stms/StateTransitionMatrix.hpp>

#include <stdexcept>

#include <astro/frames/definitions/primary_frame.hpp>
#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/equations_of_motion/EquationsOfMotion.hpp>
#include <astro/state/State.hpp>
#include <astro/state/orbital_elements/OrbitalElements.hpp>

namespace astrea {
namespace astro {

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

StateTransitionMatrix::StateTransitionMatrix(const EquationsOfMotion& eom, const State& state, const Vehicle& vehicle)
{
    (void)eom;
    (void)state;
    (void)vehicle;

    // TODO(jiuliano): numerically evaluate the STM for the active element set.
    _stm = CartesianStm<frames::primary>();

    /**
     * f(s) = [f0(s), f1(s), ..., fn(s)] where fi is the ith component of the equations of motion
     *
     * df/ds = |df0/ds0, df0/ds1, ..., df0/dsn| where dfi/ds is the partial derivative of the ith component with respect to the state vector
     *         |df1/ds0, df1/ds1, ..., df1/dsn|
     *         | ...                          |
     *         |dfn/ds0, dfn/ds1, ..., dfn/dsn|
     *
     * df/dsi = f(s + dsi) - f(s) / dsi
     * units  = (OEP - OEP)/OEi = OEP/OEi -> i.e. [da/dt]/[a], [de/dt]/[a], [di/dt]/[a], [dOmega/dt]/[a], [domega/dt]/[a], [dM/dt]/[a]
     *
     * It might be possible to use fancy metaprogramming to deduce the units of each element based on the element type but
     * that seems like a huge headache. For now, we force the elements into unitless quantities, converted using their
     * underlying units, and then force a conversion back. This makes this function implicitly unsafe from a unit perspective.
     */

    // const std::vector<double> s0 = state.force_to_double_vector();
    // const std::size_t typeIdx    = state.get_elements().index();
    // const std::vector<double> f0 = eom.compute_dynamics(state, vehicle, {}, {}).force_to_double_vector();

    // // The size of dsi will have different sensitivity based on the element type so we use a relative perturbation
    // const double relPerturbation = 1.0e-8;
    // for (std::size_t ii = 0; ii < 6; ++ii) {
    //     const auto& si   = s0[ii];
    //     const double dsi = si * relPerturbation;

    //     for (std::size_t jj = 0; jj < 6; ++jj) {
    //         // Perturb state
    //         std::vector<double> sPlusDs  = s0;
    //         std::vector<double> sMinusDs = s0;
    //         sPlusDs[ii] += dsi;
    //         sMinusDs[ii] -= dsi;

    //         // Convert back to OrbitalElements
    //         const State statePlus  = state.from_double_vector(sPlusDs, typeIdx);
    //         const State stateMinus = state.from_double_vector(sMinusDs, typeIdx);

    //         // Compute f(s + dsi)
    //         const std::vector<double> fPerturbedPlus = eom.compute_dynamics(statePlus, vehicle, {},
    //         {}).force_to_double_vector(); const std::vector<double> fPerturbedMinus =
    //             eom.compute_dynamics(stateMinus, vehicle, {}, {}).force_to_double_vector();

    //         // Compute partial derivative
    //         _stm[jj][ii] = (fPerturbedPlus[jj] - fPerturbedMinus[jj]) / (2 * dsi);
    //     }
    // }
}

} // namespace astro
} // namespace astrea