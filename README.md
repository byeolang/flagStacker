# flagStacker

**flagStacker** parses command line flags for byeol projects.

A program describes the flags it accepts, and flagStacker matches them against the
given arguments and runs the matched flags in order.

## Usage

Derive from `by::stacker` and list the flags in `_initFlags()`: a `by::flag` for each
option and a `by::command` for what the program does. Then pass the arguments to `run()`,
which reports the result and returns the exit code.

```cpp
#include <flagStacker.hpp>
```

`--help`, `--version` and `--format` are there already. A program that reports in its own
way calls `work()`, and one that only needs the parsing calls `take()`.

## Dependencies

flagStacker depends on [stela](https://github.com/byeolang/stela), which brings
[indep](https://github.com/byeolang/indep). Release packages include their libraries and
headers, so a package works on its own.

## License

This project is licensed under the same license as the byeol project.
