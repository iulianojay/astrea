

# File CovarianceRate.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**dynamics**](dir_4e88cb67f7603239f452bda8b6a29bc7.md) **>** [**CovarianceRate.cpp**](CovarianceRate_8cpp.md)

[Go to the documentation of this file](CovarianceRate_8cpp.md)


```C++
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
```


