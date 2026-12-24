/** @file */
#pragma once

#include "flagStacker/output/cmdErr.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief errors in the order they occurred
     */
    class _nout cmdErrs {
        BY(ME(cmdErrs))

    public:
        const cmdErr& operator[](nidx n) const;

    public:
        const cmdErr& add(const cmdErr& it);
        ncnt len() const;
        std::vector<cmdErr>::const_iterator begin() const;
        std::vector<cmdErr>::const_iterator end() const;

    private:
        std::vector<cmdErr> _errs;
    };
} // namespace by
