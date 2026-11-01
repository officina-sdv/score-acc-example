# SPDX-License-Identifier: Apache-2.0
# SPDX-FileCopyrightText: 2026 The Officina SDV Authors
load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_test")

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

cc_binary(
    name = "score_acc_example",
    srcs = ["main.cpp"],
    data = ["//etc:logging.json"],
    deps = [
        ":cruise_step",
        "@score_baselibs//score/mw/log",
    ],
)
