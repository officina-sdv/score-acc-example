# SPDX-License-Identifier: Apache-2.0
# SPDX-FileCopyrightText: 2026 The Officina SDV Authors
#
# Builds score-acc-example with Bazel and packages it in a slim Debian image.
#   podman build -t score-acc-example:0.1.0 .
#   docker build -f Containerfile -t score-acc-example:0.1.0 .
# Base images are pinned by digest (Debian 12 "bookworm", 2026-10-05 snapshot).

# ---- Builder: Bazel (through bazelisk) and the S-CORE GCC 12.2.0 toolchain ----
FROM docker.io/library/debian:bookworm-20261005@sha256:2c037a04925515fdd6ea85ea14a682d0e79931f5e9f5d07b6dbfc6ba12f9e858 AS builder

ARG BAZELISK_VERSION=v1.29.0
ARG BAZELISK_SHA256=5a408715e932c0250d28bd84555f12edbf70117de42f9181691c736eacc4a992
# SHA-256 of bazel-8.6.0-linux-x86_64 (the version in .bazelversion); bazelisk checks it.
ARG BAZEL_SHA256=9860da9c9386bbc023feed8f43af3105d338727d77b644fa6aeca45a4a11957c

RUN apt-get update \
 && apt-get install -y --no-install-recommends ca-certificates curl git python3 \
 && rm -rf /var/lib/apt/lists/*

RUN curl -fsSL -o /usr/local/bin/bazelisk \
      "https://github.com/bazelbuild/bazelisk/releases/download/${BAZELISK_VERSION}/bazelisk-linux-amd64" \
 && echo "${BAZELISK_SHA256}  /usr/local/bin/bazelisk" | sha256sum -c - \
 && chmod 0755 /usr/local/bin/bazelisk

# Bazel refuses some toolchains when run as root; build as an ordinary user.
RUN useradd --create-home --uid 10001 builder
USER builder
WORKDIR /home/builder/src

# Fetch Bazel from its GitHub releases in a layer of its own; bazelisk checks the checksum.
ENV BAZELISK_BASE_URL=https://github.com/bazelbuild/bazel/releases/download \
    BAZELISK_VERIFY_SHA256=${BAZEL_SHA256}
COPY --chown=builder:builder .bazelversion .
RUN USE_BAZEL_VERSION="$(cat .bazelversion)" bazelisk version

COPY --chown=builder:builder . .
RUN bazelisk build --lockfile_mode=error //src:score_acc_example \
 && mkdir -p /home/builder/out/bin /home/builder/out/etc \
 && cp bazel-bin/src/score_acc_example /home/builder/out/bin/ \
 && cp etc/logging.json /home/builder/out/etc/ \
 && bazelisk shutdown

# ---- Runtime: only the binary and its logging configuration ----
FROM docker.io/library/debian:bookworm-20261005-slim@sha256:7c7b2c966bc9ee8cedfeef67e0e279108992c77681fa595db4a9d65c06ccc587

LABEL org.opencontainers.image.title="score-acc-example" \
      org.opencontainers.image.description="Minimal Eclipse S-CORE cruise control example" \
      org.opencontainers.image.version="0.1.0" \
      org.opencontainers.image.source="https://github.com/officina-sdv/score-acc-example" \
      org.opencontainers.image.licenses="Apache-2.0"

RUN useradd --system --uid 10001 --no-create-home --shell /usr/sbin/nologin app

COPY --from=builder --chown=root:root /home/builder/out/ /opt/score-acc-example/

# mw::log reads etc/logging.json from the working directory.
WORKDIR /opt/score-acc-example
USER 10001:10001
STOPSIGNAL SIGTERM
ENTRYPOINT ["/opt/score-acc-example/bin/score_acc_example"]
