/** @file */
#pragma once

#include "flagStacker/flag/command.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief `-h` and `--help`: every flag of the program
     * @details derive from it to say more than the list.
     */
    class _nout helpFlag: public command {
        BY(ME(helpFlag, command))

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        nbool isPrior() const override;
        cmdResult run(const flagArgs& tray, stacker& s) override;

    protected:
        const strings& _getRegExpr() const override;
        /** @return what comes before the list of flags. */
        virtual std::string _getHeader(const stacker& s) const;
    };
}
