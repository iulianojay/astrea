#include <astro/state/dynamics/CovarianceRate.hpp>

#include <stdexcept>

namespace astrea {
namespace astro {

std::ostream& operator<<(std::ostream& os, const CovarianceRate& covariance)
{
    std::visit([&os](const auto& x) { os << x; }, covariance._covarianceRate);
    return os;
}

bool CovarianceRate::operator==(const CovarianceRate& other) const
{
    if (_covarianceRate.index() != other._covarianceRate.index()) [[unlikely]] { return false; }
    return std::visit(
        [&](const auto& x) -> bool {
            using T       = std::remove_cvref_t<decltype(x)>;
            const auto& y = std::get<T>(other._covarianceRate);
            return x == y;
        },
        _covarianceRate
    );
}

CovarianceRate CovarianceRate::operator+(const CovarianceRate& other) const
{
    return std::visit(
        [&](const auto& x) -> CovarianceRate {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._covarianceRate)) {
                throw std::runtime_error("Cannot perform operations on covariances from different element sets.");
            }
            return x + std::get<T>(other._covarianceRate);
        },
        _covarianceRate
    );
}

CovarianceRate& CovarianceRate::operator+=(const CovarianceRate& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._covarianceRate)) {
                throw std::runtime_error("Cannot perform operations on covariances from different element sets.");
            }
            x += std::get<T>(other._covarianceRate);
        },
        _covarianceRate
    );
    return *this;
}

CovarianceRate CovarianceRate::operator-(const CovarianceRate& other) const
{
    return std::visit(
        [&](const auto& x) -> CovarianceRate {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._covarianceRate)) {
                throw std::runtime_error("Cannot perform operations on covariances from different element sets.");
            }
            return x - std::get<T>(other._covarianceRate);
        },
        _covarianceRate
    );
}

CovarianceRate& CovarianceRate::operator-=(const CovarianceRate& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._covarianceRate)) {
                throw std::runtime_error("Cannot perform operations on covariances from different element sets.");
            }
            x -= std::get<T>(other._covarianceRate);
        },
        _covarianceRate
    );
    return *this;
}

CovarianceRate CovarianceRate::operator*(const Unitless& multiplier) const
{
    return std::visit([&](const auto& x) -> CovarianceRate { return x * multiplier; }, _covarianceRate);
}

CovarianceRate& CovarianceRate::operator*=(const Unitless& multiplier)
{
    std::visit([&](auto& x) { x *= multiplier; }, _covarianceRate);
    return *this;
}

CovarianceRate CovarianceRate::operator/(const Unitless& divisor) const
{
    return std::visit([&](const auto& x) -> CovarianceRate { return x / divisor; }, _covarianceRate);
}

CovarianceRate& CovarianceRate::operator/=(const Unitless& divisor)
{
    std::visit([&](auto& x) { x /= divisor; }, _covarianceRate);
    return *this;
}

std::vector<double> CovarianceRate::force_to_double_vector() const
{
    return std::visit([&](const auto& x) -> std::vector<double> { return x.force_to_double_vector(); }, _covarianceRate);
}

const CovarianceRate::VariantType& CovarianceRate::extract() const { return _covarianceRate; }

CovarianceRate::VariantType& CovarianceRate::extract() { return _covarianceRate; }

} // namespace astro
} // namespace astrea
