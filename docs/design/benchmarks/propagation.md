---
title: "Propagation Benchmarks"
description: "Runtime benchmarks for the Astrea propagation suite"
---

# Propagation Benchmarks

*Report generated on December 20, 2026 at 16:36:21*

*Run on **DESKTOP-CK5675I** — 6 CPUs @ 3800 MHz — 2026-12-20T16:34:23+02:00*

This report presents the propagation benchmark results for Astrea's orbital propagation suite.
Benchmarks are run using [Google Benchmark](https://github.com/google/benchmark) and cover all
supported equations of motion (EOM) types across a range of force model configurations and
propagation durations. Results are generated automatically by `scripts/run_benchmarks.sh`.

Propagation times benchmarked: **97 min** (~1 orbit), **1440 min** (1 day).
Run Configurations<sup>†</sup>:
- Gravity: 2-body, 20x20, 70x70
- Perturbations: Drag, N-Body, Solar Radiation Pressure (SRP), All

<sup>†</sup> _Two body and J2 mean propagation ignore perturbations, so are only benchmarked against the propagation times_

## Summary

| Propagator | Configurations | Fastest (ms) | Slowest (ms) |
|---|---|---|---|
| TwoBody | 2 | 0.4984 | 7.5957 |
| J2MeanVop | 2 | 0.0344 | 0.0417 |
| KeplerianVop | 30 | 17.1983 | 5406.6252 |
| EquinoctialVop | 30 | 0.5308 | 784.9987 |
| CowellsMethod | 30 | 3.5629 | 2761.6325 |

## Results

### TwoBody

!!! info "Notes"
    Keplerian two-body propagator. No force model — analytically exact for unperturbed orbits. Runtime scales with propagation duration due to step count.

| Prop Time (min) | Real Time (ms) | CPU Time (ms) | Iterations |
|---|---|---|---|
| 97 | 0.4984 | 0.4984 | 1,388 |
| 1440 | 7.5957 | 7.5956 | 92 |

### J2MeanVop

!!! info "Notes"
    Closed-form secular J2 propagator using mean variation of parameters. Extremely fast as it requires no numerical integration — runtime is essentially constant regardless of propagation duration.

| Prop Time (min) | Real Time (ms) | CPU Time (ms) | Iterations |
|---|---|---|---|
| 97 | 0.0344 | 0.0344 | 20,429 |
| 1440 | 0.0417 | 0.0417 | 16,713 |

### KeplerianVop

!!! info "Notes"
    Numerical VOP propagator in Keplerian elements. Supports full force model. Sensitive to gravity model degree/order and atmospheric drag — high-degree gravity with drag can result in very long run times.

| Prop Time (min) | Gravity | Perturbations | Real Time (ms) | CPU Time (ms) | Iterations |
|---|---|---|---|---|---|
| 97 | 2 | None | 17.1983 | 17.1978 | 41 |
| 97 | 2 | Drag | 298.8561 | 298.8459 | 2 |
| 97 | 2 | N-Body | 19.7093 | 19.7088 | 36 |
| 97 | 2 | SRP | 24.4225 | 24.4217 | 29 |
| 97 | 2 | Drag, N-Body, SRP | 349.9056 | 349.8864 | 2 |
| 97 | 20 | None | 40.4447 | 40.4444 | 17 |
| 97 | 20 | Drag | 579.0462 | 579.0329 | 1 |
| 97 | 20 | N-Body | 47.5706 | 47.5689 | 15 |
| 97 | 20 | SRP | 47.9217 | 47.9214 | 15 |
| 97 | 20 | Drag, N-Body, SRP | 623.4559 | 623.4432 | 1 |
| 97 | 70 | None | 123.2800 | 123.2728 | 6 |
| 97 | 70 | Drag | 728.7478 | 728.7267 | 1 |
| 97 | 70 | N-Body | 131.1529 | 131.1500 | 5 |
| 97 | 70 | SRP | 133.0585 | 132.6840 | 5 |
| 97 | 70 | Drag, N-Body, SRP | 756.1286 | 756.1021 | 1 |
| 1440 | 2 | None | 167.9510 | 167.9442 | 4 |
| 1440 | 2 | Drag | 2870.9857 | 2870.8874 | 1 |
| 1440 | 2 | N-Body | 199.6751 | 199.6577 | 4 |
| 1440 | 2 | SRP | 227.2367 | 227.2186 | 3 |
| 1440 | 2 | Drag, N-Body, SRP | 3366.0708 | 3364.3495 | 1 |
| 1440 | 20 | None | 259.6113 | 259.6054 | 3 |
| 1440 | 20 | Drag | 3641.9621 | 3640.0896 | 1 |
| 1440 | 20 | N-Body | 298.6511 | 298.6473 | 2 |
| 1440 | 20 | SRP | 305.4404 | 305.4331 | 2 |
| 1440 | 20 | Drag, N-Body, SRP | 3792.8273 | 3791.0882 | 1 |
| 1440 | 70 | None | 894.7261 | 894.6867 | 1 |
| 1440 | 70 | Drag | 5284.1910 | 5282.4891 | 1 |
| 1440 | 70 | N-Body | 941.0777 | 941.0444 | 1 |
| 1440 | 70 | SRP | 958.5753 | 958.5493 | 1 |
| 1440 | 70 | Drag, N-Body, SRP | 5406.6252 | 5406.4558 | 1 |

### EquinoctialVop

!!! info "Notes"
    Numerical VOP propagator in equinoctial elements. Generally more efficient than KeplerianVop for perturbed orbits due to better conditioning of the element set near circular orbits.

| Prop Time (min) | Gravity | Perturbations | Real Time (ms) | CPU Time (ms) | Iterations |
|---|---|---|---|---|---|
| 97 | 2 | None | 0.5308 | 0.5307 | 1,318 |
| 97 | 2 | Drag | 17.1051 | 17.1047 | 41 |
| 97 | 2 | N-Body | 0.5843 | 0.5842 | 1,202 |
| 97 | 2 | SRP | 0.5699 | 0.5699 | 1,228 |
| 97 | 2 | Drag, N-Body, SRP | 17.1673 | 17.1668 | 41 |
| 97 | 20 | None | 1.3759 | 1.3759 | 508 |
| 97 | 20 | Drag | 33.7682 | 33.7672 | 21 |
| 97 | 20 | N-Body | 1.4794 | 1.4794 | 473 |
| 97 | 20 | SRP | 1.4598 | 1.4598 | 481 |
| 97 | 20 | Drag, N-Body, SRP | 34.0576 | 34.0564 | 21 |
| 97 | 70 | None | 7.8958 | 7.8958 | 89 |
| 97 | 70 | Drag | 52.9394 | 52.9344 | 13 |
| 97 | 70 | N-Body | 8.0377 | 8.0376 | 86 |
| 97 | 70 | SRP | 8.1291 | 8.1290 | 86 |
| 97 | 70 | Drag, N-Body, SRP | 54.8591 | 54.8576 | 13 |
| 1440 | 2 | None | 6.7033 | 6.7033 | 105 |
| 1440 | 2 | Drag | 211.1721 | 211.1702 | 3 |
| 1440 | 2 | N-Body | 7.3417 | 7.3416 | 96 |
| 1440 | 2 | SRP | 7.2167 | 7.2166 | 97 |
| 1440 | 2 | Drag, N-Body, SRP | 213.6233 | 213.6175 | 3 |
| 1440 | 20 | None | 19.7306 | 19.7292 | 36 |
| 1440 | 20 | Drag | 484.8019 | 484.7748 | 2 |
| 1440 | 20 | N-Body | 21.3992 | 21.3980 | 33 |
| 1440 | 20 | SRP | 21.0007 | 20.9994 | 34 |
| 1440 | 20 | Drag, N-Body, SRP | 487.3355 | 487.3294 | 2 |
| 1440 | 70 | None | 115.6833 | 115.6811 | 6 |
| 1440 | 70 | Drag | 784.9987 | 783.3983 | 1 |
| 1440 | 70 | N-Body | 117.7470 | 117.7452 | 6 |
| 1440 | 70 | SRP | 116.8256 | 116.8247 | 6 |
| 1440 | 70 | Drag, N-Body, SRP | 781.8503 | 781.8079 | 1 |

### CowellsMethod

!!! info "Notes"
    Direct Cartesian numerical integration. Force model evaluation cost dominates — runtime scales linearly with force model complexity and propagation duration.

| Prop Time (min) | Gravity | Perturbations | Real Time (ms) | CPU Time (ms) | Iterations |
|---|---|---|---|---|---|
| 97 | 2 | None | 3.5629 | 3.5628 | 196 |
| 97 | 2 | Drag | 134.6178 | 134.6134 | 5 |
| 97 | 2 | N-Body | 3.9703 | 3.9702 | 177 |
| 97 | 2 | SRP | 3.8932 | 3.8931 | 180 |
| 97 | 2 | Drag, N-Body, SRP | 136.0801 | 136.0721 | 5 |
| 97 | 20 | None | 5.3379 | 5.3375 | 130 |
| 97 | 20 | Drag | 141.0932 | 141.0897 | 5 |
| 97 | 20 | N-Body | 5.7571 | 5.7568 | 122 |
| 97 | 20 | SRP | 5.8440 | 5.8439 | 120 |
| 97 | 20 | Drag, N-Body, SRP | 146.6143 | 146.6113 | 5 |
| 97 | 70 | None | 28.5527 | 28.5522 | 25 |
| 97 | 70 | Drag | 194.5303 | 194.5222 | 4 |
| 97 | 70 | N-Body | 29.0415 | 29.0410 | 24 |
| 97 | 70 | SRP | 28.9619 | 28.9606 | 24 |
| 97 | 70 | Drag, N-Body, SRP | 194.7991 | 194.7894 | 4 |
| 1440 | 2 | None | 52.5434 | 52.5425 | 13 |
| 1440 | 2 | Drag | 2032.7002 | 2030.9851 | 1 |
| 1440 | 2 | N-Body | 58.4157 | 58.4140 | 12 |
| 1440 | 2 | SRP | 57.6255 | 57.6248 | 12 |
| 1440 | 2 | Drag, N-Body, SRP | 2046.4631 | 2045.8601 | 1 |
| 1440 | 20 | None | 77.0654 | 76.8934 | 9 |
| 1440 | 20 | Drag | 2080.3362 | 2078.1253 | 1 |
| 1440 | 20 | N-Body | 83.5177 | 83.5179 | 8 |
| 1440 | 20 | SRP | 82.2856 | 82.2852 | 9 |
| 1440 | 20 | Drag, N-Body, SRP | 2080.1070 | 2080.0362 | 1 |
| 1440 | 70 | None | 405.3779 | 405.3705 | 2 |
| 1440 | 70 | Drag | 2760.7599 | 2760.6531 | 1 |
| 1440 | 70 | N-Body | 411.1790 | 411.1668 | 2 |
| 1440 | 70 | SRP | 409.5297 | 409.5217 | 2 |
| 1440 | 70 | Drag, N-Body, SRP | 2761.6325 | 2760.0438 | 1 |

