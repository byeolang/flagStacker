#include "flagStacker/flag/verFlag.hpp"
#include "flagStacker/stacker.hpp"

namespace by {

    BY(DEF_ME(verFlag))

    const nchar* me::getName() const { return "--version"; }

    const nchar* me::getDescription() const { return "the version of this program."; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^--version$"};
        return inner;
    }

    cmdResult me::run(const flagArgs&, stacker& s) { return cmdResult::success(s.getName() + " " + s.getVer()); }
}
