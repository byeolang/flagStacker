/** @file */
#pragma once

#include "flagStacker/flag/flag.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief `--format`: picks the @ref reporter
     */
    class _nout formatFlag: public flag {
        BY(ME(formatFlag, flag))

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        ncnt getArgCount() const override;

    protected:
        const strings& _getRegExpr() const override;
        cmdRes _onTake(const flagArgs& tray, stacker& s) override;
    };
}
