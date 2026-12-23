#include "flagStacker/flag/command.hpp"
#include "flagStacker/stacker.hpp"

namespace by {

    BY(DEF_ME(command))

    nbool me::canPreview() const { return false; }

    nbool me::isPrior() const { return false; }

    me::res me::_onTake(const flagArgs& tray, stacker& s) {
        s.setCommand(*this, tray);
        return MATCH;
    }
}
