#include "flagStacker/flag/formatFlag.hpp"
#include "flagStacker/stacker.hpp"

namespace by {

    BY(DEF_ME(formatFlag))

    const nchar* me::getName() const { return "--format <text|stela>"; }

    const nchar* me::getDescription() const { return "how to write the result."; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^--format$"};
        return inner;
    }

    ncnt me::getArgCount() const { return 1; }

    cmdRes me::_onTake(const flagArgs& tray, stacker& s) {
        s.setReporter(tray[1]);
        return cmdRes::success();
    }
}
