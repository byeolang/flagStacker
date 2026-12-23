/** @file */
#pragma once

#include "flagStacker/output/reporter.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief writes the message for a person: a success to out, anything else to err
     */
    class _nout textReporter: public reporter {
        BY(ME(textReporter, reporter))

    public:
        const nchar* getName() const override;
        void write(const cmdResult& res, std::ostream& out, std::ostream& err) const override;
    };
}
