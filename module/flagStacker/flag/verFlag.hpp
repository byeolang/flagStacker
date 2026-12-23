/** @file */
#pragma once

#include "flagStacker/flag/command.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief `--version`: the name and version of the program
     */
    class _nout verFlag: public command {
        BY(ME(verFlag, command))

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        cmdResult run(const flagArgs& tray, stacker& s) override;

    protected:
        const strings& _getRegExpr() const override;
    };
}
