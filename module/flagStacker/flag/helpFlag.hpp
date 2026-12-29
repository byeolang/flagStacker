/** @file */
#pragma once

#include "flagStacker/flag/cmd.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief `-h` and `--help`: every flag of the program
     * @details derive from it to say more than the list.
     */
    class _nout helpFlag: public cmd {
        BY(ME(helpFlag, cmd))

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;

    protected:
        const strings& _getRegExpr() const override;
        cmdRes _onTake(const flagArgs& tray, stacker& s) override;
        /** @return what comes before the list of flags. */
        virtual std::string _getHeader(const stacker& s) const;
    };
}
