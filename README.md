# flagStacker

**flagStacker** parses command line flags for byeol projects.

A program describes the flags it accepts, and flagStacker matches them against the
given arguments: options first, then the command, wherever it stands.

## Usage

Derive from `by::stacker` and list the flags in `_initFlags()`: a `by::flag` for each
option and a `by::cmd` for each command. Then pass the arguments to `take()`, which reports
the result and returns it with the exit code.

```cpp
#include <flagStacker.hpp>
```

`--help`, `--version` and `--format` are there already. When no command was given, `take()`
returns `cmdRes::notMatch()` and writes nothing, so the program can go on by itself.

## Dependencies

flagStacker depends on [stela](https://github.com/byeolang/stela), which brings
[indep](https://github.com/byeolang/indep). Release packages include their libraries and
headers, so a package works on its own.

## License

This project is licensed under the same license as the byeol project.
