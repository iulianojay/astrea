/**
 * @file TransferSolver.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief A type-erased transfer solver: one interface for every solver at every fidelity layer
 * @date 2026-12-30
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <concepts>
#include <memory>
#include <optional>
#include <string>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

#include <hermes/trajectory/Trajectory.hpp>
#include <hermes/transfer/TransferProblem.hpp>
#include <hermes/transfer/TransferSolution.hpp>

namespace astrea {
namespace hermes {

/**
 * @brief How a solver changes the orbit
 */
enum class ThrustModel {
    IMPULSIVE, //!< Instantaneous impulses separated by coasts
    CONTINUOUS //!< Finite thrust, steered over time
};

/**
 * @brief The fidelity layer of the multi-fidelity pipeline a solver belongs to
 */
enum class FidelityLayer {
    ANALYTIC_AND_HEURISTIC, //!< Layer 1: closed-form and rule-based solutions that need no seed
    PARAMETERIZED_DIRECT,   //!< Layer 2: parameterised direct methods (Sims-Flanagan, multiple shooting, ...)
    OPTIMAL_CONTROL,        //!< Layer 3: collocation and indirect methods
    ROBUST_AND_OPERATIONAL  //!< Layer 4: dispersion-aware and operational optimisation
};

/**
 * @brief What a solver needs and can do, so callers can check a problem fits before solving
 */
struct SolverCapabilities {
    ThrustModel thrustModel; //!< How the solver changes the orbit
    FidelityLayer layer;     //!< The fidelity layer the solver belongs to
    bool acceptsSeed;        //!< Whether the solver starts from a seed trajectory (otherwise seeds are ignored)
};

/**
 * @brief The issues that stop a problem from being solved by a solver
 */
class ValidationReport {
  public:
    /**
     * @brief Record an issue
     *
     * @param issue A human-readable description of the issue
     */
    void add_issue(std::string issue) { _issues.push_back(std::move(issue)); }

    /**
     * @brief Add every issue of another report to this one
     *
     * @param other The report to merge in
     */
    void merge(const ValidationReport& other)
    {
        _issues.insert(_issues.end(), other._issues.begin(), other._issues.end());
    }

    /**
     * @brief Get whether the problem can be solved
     *
     * @return bool True if no issue was recorded
     */
    bool is_valid() const { return _issues.empty(); }

    /**
     * @brief Get the recorded issues
     *
     * @return const std::vector<std::string>& The issues, in the order they were recorded
     */
    const std::vector<std::string>& get_issues() const { return _issues; }

    /**
     * @brief Describe every issue in one message
     *
     * @return std::string The issues joined with "; ", or an empty string if there are none
     */
    std::string describe() const;

  private:
    std::vector<std::string> _issues; //!< The recorded issues
};

/**
 * @brief Options for TransferSolver::solve
 */
struct SolveOptions {
    bool checkRoundTrip = true; //!< Re-propagate the solution to measure its consistency (as expensive as flying it again)
};

/**
 * @brief The members a type must provide to be used as a TransferSolver
 *
 * A solver holds its own target and settings. validate reports solver-specific issues (the shared propulsion checks are
 * done by TransferSolver). solve returns the shared trajectory, status and the solver's own result; TransferSolver
 * fills in the metrics and limit checks.
 */
template <typename T>
concept IsTransferSolver =
    std::copy_constructible<T> &&
    requires(const T solver, const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) {
        { solver.get_name() } -> std::convertible_to<std::string>;
        { solver.get_capabilities() } -> std::same_as<SolverCapabilities>;
        { solver.validate(problem) } -> std::same_as<ValidationReport>;
        { solver.solve(problem, dynamics, seed) } -> std::same_as<TransferSolution>;
    };

namespace detail {

/**
 * @brief The virtual interface behind TransferSolver
 */
struct TransferSolverInnerBase {
    /**
     * @brief Destroy the TransferSolverInnerBase
     */
    virtual ~TransferSolverInnerBase() = default;

    /**
     * @brief Copy the wrapped solver
     *
     * @return std::unique_ptr<TransferSolverInnerBase> A copy of the wrapped solver
     */
    virtual std::unique_ptr<TransferSolverInnerBase> clone() const = 0;

    /**
     * @brief Get the name of the wrapped solver
     *
     * @return std::string The solver's name
     */
    virtual std::string get_name() const = 0;

    /**
     * @brief Get the capabilities of the wrapped solver
     *
     * @return SolverCapabilities The solver's capabilities
     */
    virtual SolverCapabilities get_capabilities() const = 0;

    /**
     * @brief Check a problem against the wrapped solver's own requirements
     *
     * @param problem The problem to check
     * @return ValidationReport The solver-specific issues
     */
    virtual ValidationReport validate(const TransferProblem& problem) const = 0;

    /**
     * @brief Solve a problem with the wrapped solver
     *
     * @param problem The problem to solve
     * @param dynamics The dynamics to fly the solution with
     * @param seed A seed trajectory and whether it converged, for solvers that accept one
     * @return TransferSolution The solution, without metrics
     */
    virtual TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const = 0;

    /**
     * @brief Get the type of the wrapped solver
     *
     * @return const std::type_info& The wrapped solver's type
     */
    virtual const std::type_info& type() const = 0;

    /**
     * @brief Get a pointer to the wrapped solver
     *
     * @return const void* The address of the wrapped solver
     */
    virtual const void* get_ptr() const = 0;
};

/**
 * @brief The TransferSolver implementation for one concrete solver type
 *
 * @tparam T The concrete solver type
 */
template <typename T>
struct TransferSolverInner final : public TransferSolverInnerBase {
    /**
     * @brief Wrap a solver by copy
     *
     * @param value The solver to wrap
     */
    explicit TransferSolverInner(const T& value) :
        _value(value)
    {
    }

    /**
     * @brief Wrap a solver by move
     *
     * @param value The solver to wrap
     */
    explicit TransferSolverInner(T&& value) :
        _value(std::move(value))
    {
    }

    /**
     * @brief Copy the wrapped solver
     *
     * @return std::unique_ptr<TransferSolverInnerBase> A copy of the wrapped solver
     */
    std::unique_ptr<TransferSolverInnerBase> clone() const override
    {
        return std::make_unique<TransferSolverInner>(_value);
    }

    /**
     * @brief Get the name of the wrapped solver
     *
     * @return std::string The solver's name
     */
    std::string get_name() const override { return _value.get_name(); }

    /**
     * @brief Get the capabilities of the wrapped solver
     *
     * @return SolverCapabilities The solver's capabilities
     */
    SolverCapabilities get_capabilities() const override { return _value.get_capabilities(); }

    /**
     * @brief Check a problem against the wrapped solver's own requirements
     *
     * @param problem The problem to check
     * @return ValidationReport The solver-specific issues
     */
    ValidationReport validate(const TransferProblem& problem) const override { return _value.validate(problem); }

    /**
     * @brief Solve a problem with the wrapped solver
     *
     * @param problem The problem to solve
     * @param dynamics The dynamics to fly the solution with
     * @param seed A seed trajectory and whether it converged, for solvers that accept one
     * @return TransferSolution The solution, without metrics
     */
    TransferSolution
        solve(const TransferProblem& problem, const DynamicsContext& dynamics, const std::optional<TransferSeed>& seed) const override
    {
        return _value.solve(problem, dynamics, seed);
    }

    /**
     * @brief Get the type of the wrapped solver
     *
     * @return const std::type_info& The wrapped solver's type
     */
    const std::type_info& type() const override { return typeid(T); }

    /**
     * @brief Get a pointer to the wrapped solver
     *
     * @return const void* The address of the wrapped solver
     */
    const void* get_ptr() const override { return &_value; }

    T _value; //!< The wrapped solver
};

} // namespace detail

class TransferSolver;

/**
 * @brief Types that can be wrapped in a TransferSolver (any solver except TransferSolver itself)
 */
template <typename T>
concept IsGenericallyConstructableTransferSolver =
    !std::is_same_v<TransferSolver, std::remove_cvref_t<T>> && IsTransferSolver<std::remove_cvref_t<T>>;

/**
 * @brief Any transfer solver, held by value
 *
 * Every solver runs inside the same block: validate the problem (shared propulsion checks plus the solver's own),
 * solve natively, then measure the shared trajectory and check it against the problem's limits. Pipelines, sweeps and
 * optimisers can therefore hold and run solvers without knowing their types, while each solver keeps its own target
 * and settings.
 */
class TransferSolver {
  public:
    /**
     * @brief Wrap a concrete solver
     *
     * @tparam T The concrete solver type
     * @param solver The solver to wrap
     */
    template <IsGenericallyConstructableTransferSolver T>
    TransferSolver(T&& solver) :
        _ptr(std::make_unique<detail::TransferSolverInner<std::remove_cvref_t<T>>>(std::forward<T>(solver)))
    {
    }

    /**
     * @brief Copy a TransferSolver (deep-copies the wrapped solver)
     *
     * @param other The solver to copy
     */
    TransferSolver(const TransferSolver& other);

    /**
     * @brief Move a TransferSolver
     *
     * @param other The solver to move from; it is left empty
     */
    TransferSolver(TransferSolver&& other) noexcept = default;

    /**
     * @brief Copy-assign a TransferSolver (deep-copies the wrapped solver)
     *
     * @param other The solver to copy
     * @return TransferSolver& A reference to this solver
     */
    TransferSolver& operator=(const TransferSolver& other);

    /**
     * @brief Move-assign a TransferSolver
     *
     * @param other The solver to move from; it is left empty
     * @return TransferSolver& A reference to this solver
     */
    TransferSolver& operator=(TransferSolver&& other) noexcept = default;

    /**
     * @brief Destroy the TransferSolver
     */
    ~TransferSolver() = default;

    /**
     * @brief Get the name of the wrapped solver
     *
     * @return std::string The solver's name
     */
    std::string get_name() const { return _ptr->get_name(); }

    /**
     * @brief Get the capabilities of the wrapped solver
     *
     * @return SolverCapabilities The solver's capabilities
     */
    SolverCapabilities get_capabilities() const { return _ptr->get_capabilities(); }

    /**
     * @brief Check whether a problem can be solved: the propulsion the thrust model needs, then the solver's own checks
     *
     * @param problem The problem to check
     * @return ValidationReport Every issue found
     */
    ValidationReport validate(const TransferProblem& problem) const;

    /**
     * @brief Solve a problem: validate, solve natively, then measure the solution and check it against the limits
     *
     * The limit checks cover the maximum duration and, when the propulsion sets one, the maximum delta-v per impulse.
     *
     * A seed is ignored (with a diagnostic) by solvers that do not accept one.
     *
     * @param problem The problem to solve
     * @param dynamics The dynamics to fly the solution with
     * @param seed A seed trajectory and whether it converged, for solvers that accept one
     * @param options What to measure after solving
     * @return TransferSolution The solution, its status and metrics, and the solver's own result
     * @throws std::invalid_argument If validation finds any issue
     */
    TransferSolution solve(
        const TransferProblem& problem,
        const DynamicsContext& dynamics,
        const std::optional<TransferSeed>& seed = std::nullopt,
        const SolveOptions& options             = {}
    ) const;

    /**
     * @brief Get the wrapped solver
     *
     * @tparam T The expected concrete solver type
     * @return const T* The wrapped solver, or nullptr if it is of a different type
     */
    template <IsTransferSolver T>
    const T* extract() const noexcept
    {
        return _ptr->type() == typeid(T) ? static_cast<const T*>(_ptr->get_ptr()) : nullptr;
    }

  private:
    std::unique_ptr<detail::TransferSolverInnerBase> _ptr; //!< The wrapped solver
};

} // namespace hermes
} // namespace astrea
