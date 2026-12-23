/** @file */
#pragma once

#include "flagStacker/flag/flag.hpp"
#include "flagStacker/output/cmdResult.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief a flag that does the work of the program, such as `install` or `--help`
     * @details taking it only selects it. @ref stacker runs it once every flag was read, so an
     *          option after the command still counts, and nothing runs after a bad argument.
     */
    class _nout command: public flag {
        BY(ME(command, flag))

    public:
        /** @param tray the name it was called by, then its arguments. */
        virtual cmdResult run(const flagArgs& tray, stacker& s) = 0;
        /** @return whether it can show its changes without making them, for @ref dryRunFlag. */
        virtual nbool canPreview() const;
        /**
         * @return whether it runs whatever else was given, a bad argument included. only the first
         *         one runs when several are given.
         */
        virtual nbool isPrior() const;

    protected:
        res _onTake(const flagArgs& tray, stacker& s) override;
    };
}
