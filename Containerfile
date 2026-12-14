# SPDX-License-Identifier: Apache-2.0
# SPDX-FileCopyrightText: 2026 The Officina SDV Authors
#
# Builds score-acc-example with Bazel and packages it in a minimal distroless image.
#   podman build -t score-acc-example:0.1.0 .
#   docker build -f Containerfile -t score-acc-example:0.1.0 .
# Both base images are pinned by digest. The builder's packages come from the Debian
# snapshot archive at the date of its base image, so the build is reproducible.

# ---- Builder: Bazel (through bazelisk) and the S-CORE GCC 12.2.0 toolchain ----
FROM docker.io/library/debian:bookworm-20261005@sha256:2c037a04925515fdd6ea85ea14a682d0e79931f5e9f5d07b6dbfc6ba12f9e858 AS builder

ARG BAZELISK_VERSION=v1.29.0
ARG BAZELISK_SHA256=5a408715e932c0250d28bd84555f12edbf70117de42f9181691c736eacc4a992
# SHA-256 of bazel-8.6.0-linux-x86_64 (the version in .bazelversion); bazelisk checks it.
ARG BAZEL_SHA256=9860da9c9386bbc023feed8f43af3105d338727d77b644fa6aeca45a4a11957c

# Date of the builder base image; apt installs from the Debian snapshot archive at that time.
ARG DEBIAN_SNAPSHOT=20261005T000000Z

RUN printf '%s\n' \
      'Types: deb' \
      "URIs: http://snapshot.debian.org/archive/debian/${DEBIAN_SNAPSHOT}" \
      'Suites: bookworm bookworm-updates' \
      'Components: main' \
      'Signed-By: /usr/share/keyrings/debian-archive-keyring.gpg' \
      '' \
      'Types: deb' \
      "URIs: http://snapshot.debian.org/archive/debian-security/${DEBIAN_SNAPSHOT}" \
      'Suites: bookworm-security' \
      'Components: main' \
      'Signed-By: /usr/share/keyrings/debian-archive-keyring.gpg' \
      > /etc/apt/sources.list.d/debian.sources \
 && apt-get -o Acquire::Check-Valid-Until=false update \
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
# Distroless base without a shell or package manager: glibc only (the binary links
# libstdc++ statically). The "nonroot" variant runs as uid/gid 65532.
FROM gcr.io/distroless/base-nossl-debian13:nonroot@sha256:a6d287ece9070d33e24682f426e24c95f3ee30ca5a5ffc0826d6be87aba0441b

LABEL org.opencontainers.image.title="score-acc-example" \
      org.opencontainers.image.description="Minimal Eclipse S-CORE cruise control example" \
      org.opencontainers.image.version="0.1.0" \
      org.opencontainers.image.source="https://github.com/officina-sdv/score-acc-example" \
      org.opencontainers.image.licenses="Apache-2.0"

COPY --from=builder --chown=0:0 /home/builder/out/ /opt/score-acc-example/

# mw::log reads etc/logging.json from the working directory.
WORKDIR /opt/score-acc-example
USER 65532:65532
STOPSIGNAL SIGTERM
ENTRYPOINT ["/opt/score-acc-example/bin/score_acc_example"]
