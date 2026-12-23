#include "flagStacker/flag/dryRunFlag.hpp"
#include "flagStacker/flag/command.hpp"

namespace by {

    BY(DEF_ME(dryRunFlag))

    const nchar* me::getName() const { return "--dry-run"; }

    const nchar* me::getDescription() const { return "shows the changes without making them."; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^--dry-run$"};
        return inner;
    }

    nbool me::isFor(const command& cmd) const { return cmd.canPreview(); }

    nbool me::isOn() const { return _isOn; }

    me::res me::_onTake(const flagArgs&, stacker&) {
        _isOn = true;
        return MATCH;
    }
}
