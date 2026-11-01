<!--
SPDX-FileCopyrightText: 2026 The Officina SDV Authors
SPDX-License-Identifier: Apache-2.0
-->

# score-acc-example

A minimal [Eclipse S-CORE](https://eclipse-score.github.io/) v0.9 application in C++, built with
Bazel. It is a teaching example: small enough to read in a few minutes, and complete enough to
build, test, package as a container image and run.

The application runs one cruise-control step at 10 Hz:

- inputs: a set speed and the current speed of a simulated vehicle (the set speed alternates
  between 100 km/h and 80 km/h every 30 s; a slowly changing road grade disturbs the speed);
- output: an acceleration request in m/s^2, proportional to the speed error and clamped to
  [-3, +2] m/s^2.

It logs with S-CORE `mw::log`: a few start-up messages, then one line per second. It runs until it
receives `SIGINT` (Ctrl+C) or `SIGTERM`, then stops cleanly with exit code 0.

| Path | Content |
|---|---|
| `src/cruise_step.h`, `src/cruise_step.cpp` | The cruise-control step (no I/O, no threads) |
| `src/cruise_step_test.cpp` | Unit tests for the step (GoogleTest) |
| `src/main.cpp` | The application: 10 Hz loop, simulated vehicle, logging, signal handling |
| `etc/logging.json` | `mw::log` configuration: application ID `SACC`, console output, level info |
| `Containerfile` | Multi-stage container build |

S-CORE modules used: `score_baselibs` 0.2.12 (`mw::log` front end), `score_logging` 0.2.4,
`score_bazel_platforms` 1.1.0 and `score_bazel_cpp_toolchains` 0.5.4 (GCC 12.2.0). Exact versions
and registry hashes are pinned in `MODULE.bazel.lock`.

## Prerequisites

- Linux on x86_64.
- To build with Bazel: [bazelisk](https://github.com/bazelbuild/bazelisk) (it fetches Bazel
  8.6.0, as set in `.bazelversion`), `git` and network access to GitHub and the Bazel Central
  Registry. The GCC 12.2.0 toolchain is downloaded by the build; no host compiler is needed.
- To build the container image: `podman` or `docker`. The image build needs network access too.

## Build and test with Bazel

```sh
bazelisk test //...
```

```sh
bazelisk run //src:score_acc_example
```

The application prints its start-up messages and one line per second, for example:

```text
... SACC DFLT log info verbose 1 score-acc-example 0.1.0 starting
... SACC DFLT log info verbose 1 cruise step: gain 0.50 1/s, acceleration limits [-3.0, +2.0] m/s^2
... SACC DFLT log info verbose 1 control loop at 10 Hz on a simulated speed signal; set speed 100 km/h and 80 km/h, alternating every 30 s
... SACC DFLT log info verbose 1 running; stop with Ctrl+C (SIGINT) or SIGTERM
... SACC DFLT log info verbose 1 t=   0 s  set 100.0 km/h  speed  80.0 km/h  request +2.00 m/s^2
... SACC DFLT log info verbose 1 t=   1 s  set 100.0 km/h  speed  87.0 km/h  request +1.81 m/s^2
```

Stop it with Ctrl+C. `mw::log` reads its configuration from `etc/logging.json`, relative to the
working directory or to the parent of the binary's directory.

## Build and run the container image

The `Containerfile` at the repository root builds the binary with Bazel in a builder stage and
copies only the binary and its logging configuration into a distroless Debian 13 image (glibc
only, no shell or package manager) that runs as the non-root user 65532. Both base images are
pinned by digest, and the builder installs its packages from the Debian snapshot archive at a
fixed date, so the build is reproducible.

```sh
podman build -t score-acc-example:0.1.0 .
```

```sh
podman run --rm score-acc-example:0.1.0
```

With Docker, use `docker build -f Containerfile -t score-acc-example:0.1.0 .` and
`docker run --rm score-acc-example:0.1.0`. Stop the container with Ctrl+C, `podman stop` or
`docker stop`; the application exits with code 0.

## Use with Officina SDV

This repository is the sample workload of the Officina SDV walk-through "Example: your first image
on the lab". There you build this image, push it to the lab's registry project
`officina-integration`, sign it with your team's cosign key, check its signature and scan result,
and run it from the registry by digest.

## License

Apache-2.0. See [LICENSE](LICENSE).
