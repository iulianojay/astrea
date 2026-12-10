# Examples

Welcome to the **Astrea** examples collection! These practical, runnable examples demonstrate how to use the library for real-world astrodynamics and aerospace engineering scenarios, from basic orbital mechanics calculations to advanced mission analysis applications.


## Other Resources

- **[Getting Started](../getting_started/index.md)** - Installation and first steps with Astrea
- **[Project Structure](../getting_started/project_structure.md)** - Understanding Astrea's architecture
- **[Design](../design/index.md)** - Architectural principles and design patterns



## Example Outputs Built with Astrea
In order to demonstrate and expand the core libraries in Astrea, a simple revisit analysis tool was added to the code. This tool, Trace, uses the foundational Astrea libraries, builds on-top of them, and provides a good set of examples on how one might safely expand and make use of the library in larger projects. Some of the features will be ingested into the core astrodynamics sub-library, but for now, their separation is used as both a practical testing ground and a demonstration of real-world practical applications.

<center>
  <img src="../assets/images/avg-daily-visibility.png" alt="Average Daily Visibility" width="45%"/>
  <img src="../assets/images/mean-time-to-access.png" alt="Mean Time to Access" width="45%"/>
  <img src="../assets/images/avg-folds-of-coverage.png" alt="Average Folds of Coverage" width="45%"/>
</center>

These images are some of the outputs from a simple example run of Trace. See the [Trace documentation](../tools/trace/index.md) for what the tool does, how to run it, its inputs and outputs, and how it computes access windows.
