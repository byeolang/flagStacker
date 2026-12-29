/** @file */
#pragma once

#include "flagStacker/flag/flag.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief a flag that does the work of the program, such as `install` or `--help`
     * @details it's taken like any other flag, but last: every option around it was taken by then, and
     *          it isn't taken at all once there was an error. a command line has one at most.
     */
    class _nout cmd: public flag {
        BY(ME(cmd, flag))

    public:
        nbool isCmd() const override;
    };
} // namespace by
