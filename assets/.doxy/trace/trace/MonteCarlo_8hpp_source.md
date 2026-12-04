

# File MonteCarlo.hpp

[**File List**](files.md) **>** [**analysis**](dir_46c4498db40ce3dbd9ced60b5dc27dd1.md) **>** [**MonteCarlo.hpp**](MonteCarlo_8hpp.md)

[Go to the documentation of this file](MonteCarlo_8hpp.md)


```C++

#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

namespace astrea {
namespace trace {

struct MonteCarloRun {
    std::size_t index;                                          
    nlohmann::json config;                                      
    std::vector<std::pair<std::string, nlohmann::json>> parameters; 
};

std::vector<MonteCarloRun> expand_monte_carlo(const nlohmann::json& baseConfig);

std::size_t clear_previous_monte_carlo_results(const std::filesystem::path& outdir);

nlohmann::json monte_carlo_manifest(const std::vector<MonteCarloRun>& runs);

} // namespace trace
} // namespace astrea
```


