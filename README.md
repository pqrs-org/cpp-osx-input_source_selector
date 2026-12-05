[![Build Status](https://github.com/pqrs-org/cpp-osx-input_source_selector/workflows/CI/badge.svg)](https://github.com/pqrs-org/cpp-osx-input_source_selector/actions)
[![License](https://img.shields.io/badge/license-Boost%20Software%20License-blue.svg)](https://github.com/pqrs-org/cpp-osx-input_source_selector/blob/main/LICENSE.md)

# cpp-osx-input_source_selector

Call slots when Input Source is changed.

## Requirements

cpp-osx-input_source_selector depends the following classes.

-   [pqrs::dispatcher](https://github.com/pqrs-org/cpp-dispatcher)
-   [pqrs::hash](https://github.com/pqrs-org/cpp-hash)
-   [pqrs::json](https://github.com/pqrs-org/cpp-json)
-   [pqrs::osx::input_source](https://github.com/pqrs-org/cpp-osx-input_source)

## Install

Copy `include/pqrs` and `vendor/vendor/include` directories into your include directory.

## Refreshing vendored dependencies

Run the following command from the repository root.

```shell
make -C vendor update
```
