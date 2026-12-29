#include "flagStacker/flag/cmd.hpp"

namespace by {

    BY(DEF_ME(cmd))

    nbool me::isCmd() const { return true; }
} // namespace by
