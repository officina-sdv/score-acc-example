<!--
SPDX-FileCopyrightText: 2026 The Officina SDV Authors
SPDX-License-Identifier: Apache-2.0
-->

# Source code of the example

`src/`

| File | Bazel target | Content |
|---|---|---|
| `cruise_step.h`, `cruise_step.cpp` | `//src:cruise_step` | One step of the cruise controller: set speed and current speed in, acceleration request out, clamped to [-3, +2] m/s^2. No I/O, no threads. Returns 0 when an input is not a finite number |
| `cruise_step_test.cpp` | `//src:cruise_step_test` | GoogleTest unit tests of the step: proportional response, both limits, configurable gain, invalid input |
| `main.cpp` | `//src:score_acc_example` | The application: 10 Hz loop, simulated vehicle, logging through S-CORE `mw::log`, stop on `SIGINT` or `SIGTERM` |

The application reads its logging configuration from [`../etc`](../etc/README.md). The [`Containerfile`](../Containerfile) builds `//src:score_acc_example` and packages it.

## Build, test and run

From the repository root:

```sh
bazelisk test //src:cruise_step_test
bazelisk run //src:score_acc_example
```
