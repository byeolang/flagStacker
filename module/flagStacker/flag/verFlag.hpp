/** @file */
#pragma once

#include "flagStacker/flag/cmd.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief `--version`: the name and version of the program
     */
    class _nout verFlag: public cmd {
        BY(ME(verFlag, cmd))

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;

    protected:
        const strings& _getRegExpr() const override;
        cmdRes _onTake(const flagArgs& tray, stacker& s) override;
    };
}
