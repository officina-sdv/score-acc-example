# SPDX-License-Identifier: Apache-2.0
# SPDX-FileCopyrightText: 2026 The Officina SDV Authors
load("@rules_cc//cc:defs.bzl", "cc_library", "cc_test")

cc_library(
    name = "cruise_step",
    srcs = ["cruise_step.cpp"],
    hdrs = ["cruise_step.h"],
)

cc_test(
    name = "cruise_step_test",
    size = "small",
    srcs = ["cruise_step_test.cpp"],
    deps = [
        ":cruise_step",
        "@googletest//:gtest_main",
    ],
)
