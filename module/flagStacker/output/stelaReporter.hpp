/** @file */
#pragma once

#include "flagStacker/output/reporter.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief writes one stela document to out, a failure included
     * @code
     *  schemaVer := 1
     *  success := false
     *  errors := {
     *      def: code := "UNEXPECTED_ARG", message := "unexpected argument: --a",
     *      def: code := "UNEXPECTED_ARG", message := "unexpected argument: --b",
     *  }
     * @endcode
     */
    class _nout stelaReporter: public reporter {
        BY(ME(stelaReporter, reporter))

    public:
        static constexpr nint SCHEMA_VER = 1;

    public:
        const nchar* getName() const override;
        void write(const cmdRes& res, std::ostream& out, std::ostream& err) const override;
    };
}
