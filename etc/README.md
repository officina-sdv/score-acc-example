<!--
SPDX-FileCopyrightText: 2026 The Officina SDV Authors
SPDX-License-Identifier: Apache-2.0
-->

# Logging configuration of the application

`etc/`

| File | Content |
|---|---|
| `logging.json` | S-CORE `mw::log` configuration: application ID `SACC`, console output, level info |
| `BUILD` | Exports `logging.json`, so the binary target in [`../src`](../src/README.md) carries it as run-time data |

`mw::log` looks for `etc/logging.json` relative to the working directory, or relative to the parent of the binary's directory. The [`Containerfile`](../Containerfile) copies the file to `/opt/score-acc-example/etc/` and sets the working directory to `/opt/score-acc-example`, so the image finds it without any option.

To change the log level, edit `logLevel` and `logLevelThresholdConsole` in `logging.json`, then run from the repository root:

```sh
bazelisk run //src:score_acc_example
```
