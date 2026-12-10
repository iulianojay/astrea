

# File analysis.hpp

[**File List**](files.md) **>** [**analysis**](dir_46c4498db40ce3dbd9ced60b5dc27dd1.md) **>** [**analysis.hpp**](analysis_8hpp.md)

[Go to the documentation of this file](analysis_8hpp.md)


```C++

#pragma once

#include <filesystem>

#include <nlohmann/json.hpp>

#include <trace/analysis/TraceConfig.hpp>
#include <trace/analysis/stats/AccessStats.hpp>
#include <trace/analysis/stats/FoldsOfCoverage.hpp>
#include <trace/risesets/AccessArray.hpp>

namespace astrea {
namespace trace {

struct AnalysisResult {
    AccessArray accesses;  
    AccessStats stats;     
    FoldsOfCoverage folds; 
};

struct RunInfo {
    int index                 = 0;                        
    nlohmann::json parameters = nlohmann::json::object(); 
    nlohmann::json config;                                
    bool plotRun = true;                                  
};

AnalysisResult run_trace_analysis(const TraceConfig& config, const RunInfo& run = {});

void plot_monte_carlo_results(const std::filesystem::path& dbPath, const bool printProgress);

} // namespace trace
} // namespace astrea
```


