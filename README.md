<!--
SPDX-FileCopyrightText: 2026 The Officina SDV Authors
SPDX-License-Identifier: Apache-2.0
-->

# score-acc-example

score-acc-example is a minimal [Eclipse S-CORE](https://eclipse-score.github.io/) v0.9 application in C++, built with Bazel and packaged in a small distroless container image: the sample that an OEM or Tier-1 engineer builds, pushes, signs, scans and runs by digest in the first-image walk-through of [Officina SDV](https://github.com/officina-sdv/officina-sdv), the open-source, on-premises software factory for the software-defined vehicle (SDV).

[![ci](https://github.com/officina-sdv/score-acc-example/actions/workflows/ci.yml/badge.svg)](https://github.com/officina-sdv/score-acc-example/actions/workflows/ci.yml)

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/images/example-blocks-dark.svg">
    <img src="docs/images/example-blocks.svg" alt="Block diagram: inside a distroless container image, a 10 Hz loop connects a simulated vehicle and the cruise step, and logs one line per second through S-CORE mw::log" width="860">
  </picture>
</p>

It is a teaching example: small enough to read in a few minutes, and complete enough to build, test, package as a container image and run.

## What it shows

| Topic | In this repository |
|---|---|
| A first S-CORE application | One cruise-control step at 10 Hz, logging with S-CORE `mw::log` |
| A reproducible Bazel build | Bazel 8.6.0 through bazelisk, the S-CORE GCC 12.2.0 toolchain, versions and registry hashes pinned in `MODULE.bazel.lock` |
| Unit tests | GoogleTest tests of the cruise step, which has no I/O and no threads |
| A minimal container image | Multi-stage `Containerfile`: distroless Debian 13 runtime (glibc only, no shell or package manager), non-root user 65532, both base images pinned by digest |
| A clean stop | Runs until `SIGINT` or `SIGTERM`, then exits with code 0 |

## How it works

The application runs one cruise-control step at 10 Hz:

- inputs: a set speed and the current speed of a simulated vehicle (the set speed alternates between 100 km/h and 80 km/h every 30 s; a slowly changing road grade disturbs the speed);
- output: an acceleration request in m/s^2, proportional to the speed error and clamped to [-3, +2] m/s^2.

It logs with S-CORE `mw::log`: a few start-up messages, then one line per second.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/images/first-image-flow-dark.svg">
    <img src="docs/images/first-image-flow.svg" alt="Flow from source to a running image: source, Bazel build and test, and container image in this repository, then push, sign, check and run by digest in the Officina SDV first-image walk-through" width="860">
  </picture>
</p>

*From source to a running image: the first row is in this repository, the second row is done in the Officina SDV walk-through.*

| Path | Content |
|---|---|
| [`src/`](src/README.md) `cruise_step.h`, `cruise_step.cpp` | The cruise-control step (no I/O, no threads) |
| `src/cruise_step_test.cpp` | Unit tests for the step (GoogleTest) |
| `src/main.cpp` | The application: 10 Hz loop, simulated vehicle, logging, signal handling |
| [`etc/`](etc/README.md) `logging.json` | `mw::log` configuration: application ID `SACC`, console output, level info |
| `Containerfile` | Multi-stage container build |

S-CORE modules used: `score_baselibs` 0.2.12 (`mw::log` front end), `score_logging` 0.2.4, `score_bazel_platforms` 1.1.0 and `score_bazel_cpp_toolchains` 0.5.4 (GCC 12.2.0). Exact versions and registry hashes are pinned in `MODULE.bazel.lock`.

## Run it

Prerequisites:

- Linux on x86_64.
- To build with Bazel: [bazelisk](https://github.com/bazelbuild/bazelisk) (it fetches Bazel 8.6.0, as set in `.bazelversion`), `git` and network access to GitHub and the Bazel Central Registry. The GCC 12.2.0 toolchain is downloaded by the build; no host compiler is needed.
- To build the container image: `podman` or `docker`. The image build needs network access too.

### Build and test with Bazel

```sh
bazelisk test //...
```

```sh
bazelisk run //src:score_acc_example
```

Stop it with Ctrl+C. `mw::log` reads its configuration from `etc/logging.json`, relative to the working directory or to the parent of the binary's directory.

### Build and run the container image

The `Containerfile` at the repository root builds the binary with Bazel in a builder stage and copies only the binary and its logging configuration into the runtime image. The builder installs its packages from the Debian snapshot archive at a fixed date, so the build is reproducible.

```sh
podman build -t score-acc-example:0.1.0 .
```

```sh
podman run --rm score-acc-example:0.1.0
```

With Docker, use `docker build -f Containerfile -t score-acc-example:0.1.0 .` and `docker run --rm score-acc-example:0.1.0`. Stop the container with Ctrl+C, `podman stop` or `docker stop`; the application exits with code 0.

## What it looks like

The application prints its start-up messages and one line per second, for example:

```text
... SACC DFLT log info verbose 1 score-acc-example 0.1.0 starting
... SACC DFLT log info verbose 1 cruise step: gain 0.50 1/s, acceleration limits [-3.0, +2.0] m/s^2
... SACC DFLT log info verbose 1 control loop at 10 Hz on a simulated speed signal; set speed 100 km/h and 80 km/h, alternating every 30 s
... SACC DFLT log info verbose 1 running; stop with Ctrl+C (SIGINT) or SIGTERM
... SACC DFLT log info verbose 1 t=   0 s  set 100.0 km/h  speed  80.0 km/h  request +2.00 m/s^2
... SACC DFLT log info verbose 1 t=   1 s  set 100.0 km/h  speed  87.0 km/h  request +1.81 m/s^2
```

## Project status

Works today: the Bazel build and unit tests, the container image build, and the `ci` workflow (licensing check, build and test, image build and scan; nothing is pushed). The example runs on Linux x86_64 only and uses a simulated speed signal, not a vehicle bus.

## How it relates to Officina SDV

This repository is the sample workload of the [Officina SDV](https://github.com/officina-sdv/officina-sdv) walk-through "Example: your first image on the lab". There you build this image, push it to the lab's registry project `officina-integration`, sign it with your team's cosign key, check its signature and scan result, and run it from the registry by digest. Website: [officina-sdv.github.io](https://officina-sdv.github.io).

## License

Apache-2.0. See [LICENSE](LICENSE).
