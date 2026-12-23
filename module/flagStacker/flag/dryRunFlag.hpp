/** @file */
#pragma once

#include "flagStacker/flag/flag.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief `--dry-run`: shows what a command would change
     * @details not in every program, so one that needs it adds it.
     */
    class _nout dryRunFlag: public flag {
        BY(ME(dryRunFlag, flag))

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        nbool isFor(const command& cmd) const override;

        nbool isOn() const;

    protected:
        const strings& _getRegExpr() const override;
        res _onTake(const flagArgs& tray, stacker& s) override;

    private:
        nbool _isOn = false;
    };
}
