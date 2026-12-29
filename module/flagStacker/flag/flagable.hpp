#pragma once

#include "flagStacker/flag/flagArgs.hpp"
#include "flagStacker/output/cmdRes.hpp"

namespace by {
    class stacker;

    class _nout flagable {
    public:
        /**
         * @brief handles a, all of which is for this.
         * @return cmdRes::notMatch() when there was nothing to do.
         */
        virtual cmdRes take(flagArgs& a, stacker& s) = 0;
        virtual nbool canTake(const std::string& pattern) const = 0;
        /** @return whether it does the work of the program. see @ref cmd. */
        virtual nbool isCmd() const = 0;
    };
}
