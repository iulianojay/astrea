# Design

This section provides documentation of Astrea's design philosophy, architecture, and some implementation details. These documents are an attempt to explain the reasoning behind key design decisions and provide insights for contributors, researchers, and advanced users who want to understand how Astrea works under the hood.

### Overview

The following sections provide in-depth coverage of specific design aspects:
- [Architecture](architecture.md)
- [Type System](type_system.md)
- [Performance](performance.md)
- [Extensibility](extensibility.md)
- [Testing](testing.md)

## Design Principles
The driving motivation behind this library as a whole was two fold. 1) Constantly dealing with frame and unit conversion errors is awful and I wanted to leverage the powerful modern C++ features to ensure that these errors were caught at compile time and were guaranteed to be correct if you got past the compiler. 2) Many modern astrodynamics libraries look and feel like they were written in the 90s. Endless function bloat with global states, difficult, endless abstractions, and huge bloat to cater to users who are more interested in convenience than correctness. Surely, some of the things here aren't perfect, and many of what is here only got here through many redesigns, but the hope is that this library can be an example of the potential and power of modern C++ in the field of astrodynamics and aerospace engineering. 

### 1. Explicit Over Implicit

In general, implicit behaviors, flags, methods, and processes are easier to design. It takes less effort and time to hide implementations so they can be mutated in order to fit new use cases. However, the price you pay is typically increasing complexity and decreasing clarity. Astrea favors explicitness over implicitness, even if it means more verbose code. The bedrock of this library, it's type system, takes this to a level that no other astrodynamics library ever has by baking in both strongly-typed quantities and coordinate frames into the type system itself. This means that you cannot accidentally mix units or frames, and you cannot accidentally use a quantity in a context where it doesn't make sense, you cannot perform illegal frame transformations, or accidentally make a rotation that doesn't include frame aberrations. The compiler will catch these errors for you, and the error messages will (hopefully) be clear and actionable.

A usual form for a position vector, for example, might look like this:
```cpp
Vector3<double> position = {1.0, 2.0, 3.0}; 
```
when a user passes this around, either it must be meticulously tracked or accompanied by some kind of parameterized metadata to indicate what frame and units it is in. Nothing stops a user from accidentally treating this vector as a velocity, or passing it to a function that expects a vector in a different frame or unit. This is error prone and difficult to maintain. Some of the most famous examples of software failure ever in aerospace have come from exactly these kinds of unit errors. 

In Astrea, the same position vector would look like this:
```cpp
CartesianVector<Distance, frames::earth::icrf> position = {1.0 * m, 2.0 * m, 3.0 * m}; 
```
This is more verbose, and it puts more onus on the user to both understand what they're doing at a deeper level and to deal with more complex nuances of the type system. However, it automatically guarantees that this object has both it's units and frame available as a zero-cost abstraction at compile time. It is not possible to mutate this vector into a different frame or unit without explicitly doing so, and the compiler will catch any attempts to do so implicitly. This is a huge win for correctness and safety, and it is the foundation of the library's design philosophy. 

### 2. Fail Fast and Loud

Error handling is a contentious topic. The Java and Go programmers especially have paid the price of constant error checking, needing to write hundreds of lines of boilerplate just to pass errors up the stack. While there's no perfect solution to the problem in general, Astrea favors a fail-fast and loud approach to error handling. This means that errors should be detected as early as possible, and when they are detected, they should provide clear and actionable diagnostic information. There are no try-catch blocks in the astrodynamics core library, and the goal is to have it remain that way.

### 3. Composition and Type-Erasure Over Inheritance

Astrea uses composition and template-based design patterns rather than deep inheritance hierarchies to achieve flexibility and extensibility. Inheritance is a powerful tool, but, anecdotally, it's often difficult to seat your code inside a 3rd party library's inheritance hierarchy without needing to make significant changes to either your own code or the library itself. This is especially true when the library is designed with a specific use case in mind, and your use case is different (they always are). Astrea uses type-erasure and composition to allow users to extend the library without needing to modify it or inherit from its classes where user extensibility is expected. Inheritance is currently only used in places where extension is expected to be possible, but uncommon (such as the perturbations), but should that change, the library will likely be refactored to use type-erasure in those cases instead.

### 4. Compile Time vs. Runtime Performance

Astrodynamics calculations remain to be one of the places where runtime performance can be a critical concern; while many public astrodynamics libraries focus on availability and marketing to the largest possible user base, Astrea's primary focus is on correctness and performance. Optimization, embedded systems, and real-time applications all require that calculations be performed as quickly as possible. To facilitate this, Astrea tries to lean into as many compile-time optimizations as it can. For example, instead of reading files at runtime, SPICE kernels are translated into large static objects at compile time; earth orientation and space weather parameters follow suit. Most functions are built to be constexpr, and the type system is designed to allow for as much compile-time evaluation as possible -- it's even possible to decompose frame rotations so they're evaluated entirely at compile-time. Approximations, linearizations, and other "short-cuts" are taken whenever it can be concretely shown that the expected error is small enough to be negligible (or within associated modeling errors), and the library is designed to allow users to toggle these on and off as needed. 

As it currently stands, Astrea is one of the fastest astrodynamics libraries available, and it is expected that this will continue to improve as the library matures.

### 5. Dependency Management
C++ dependency management is a difficult problem with no clear solution given the current state of the language. One imagines an ideal world where libraries are small, independent, and easily composable, but the drive to minimize dependencies and thus ease installation overhead has led to a proliferation of large, monolithic libraries that duplicate existing functionality from well-established and trusted libraries. Astrodynamics is foundational for many programs, but it isn't simple enough to have no dependencies without sacrificing functionality or rebuilding many existing solutions. Astrea tries to strike a balance between these two extremes -- when a solution already exists in a well-established library, Astrea will use it rather than reinventing the wheel. However, when a solution does not exist, or the existing solutions don't quite fit into the ecosystem, Astrea will implement its own solution. The goal is to minimize dependencies while still providing a high-quality and performant library.