

# File MeanElementHistory.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**MeanElementHistory.hpp**](MeanElementHistory_8hpp.md)

[Go to the documentation of this file](MeanElementHistory_8hpp.md)


```C++

#pragma once

#include <vector>

#include <astro/state/MeanElementSet.hpp>
#include <astro/time/Date.hpp>

namespace astrea {
namespace astro {

class MeanElementHistory {
  public:
    const std::vector<MeanElementSet>& get_sets() const { return _sets; }

    const MeanElementSet& get_first() const;

    const MeanElementSet& get_last() const;

    MeanElementSet get_set_at(const Date& epoch) const;

    void append(const MeanElementSet& set) { _sets.push_back(set); }

    void prepend(const MeanElementSet& set) { _sets.insert(_sets.begin(), set); }

  private:
    std::vector<MeanElementSet> _sets; 
};

} // namespace astro
} // namespace astrea
```


