/** @file */
#pragma once

#include "flagStacker/output/cmdResult.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief writes the result of a program in one output format
     * @details @ref formatFlag picks one by its name.
     */
    class _nout reporter {
        BY(ME(reporter))

    public:
        virtual ~reporter() = default;

    public:
        /** @return what `--format` takes to pick this. */
        virtual const nchar* getName() const = 0;
        virtual void write(const cmdResult& res, std::ostream& out, std::ostream& err) const = 0;
    };
}
