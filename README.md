# flagStacker

**flagStacker** parses command line flags for byeol projects.

A program describes the flags it accepts, and flagStacker matches them against the
given arguments and runs the matched flags in order.

## Usage

Derive from `by::stacker` and list the flags in `_initFlags()`. Then pass the
arguments to `take()`.

```cpp
#include <flagStacker.hpp>
```

## Dependencies

flagStacker depends on [indep](https://github.com/byeolang/indep). Release packages
include indep's library and headers, so a package works on its own.

## License

This project is licensed under the same license as the byeol project.
