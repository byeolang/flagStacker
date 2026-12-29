/// @file
#pragma once

#include "flagStacker/common/dep.hpp"

namespace by {

    class stacker;
    class cmdErr;

#undef __WHEN_OBJECT__
#define __WHEN_OBJECT__ __flagStacker_when__

    /** @ingroup flagStacker
     *  @brief WHEN that also reports a @ref cmdErr
     *  @code
     *      WHEN(_cmd) .err(*this, cmdErrCode::UNEXPECTED_ARG.with("--a")).ret();
     *  @endcode
     */
    class _nout __WHEN_OBJECT__: public __clog_when__ {
        BY(ME(__WHEN_OBJECT__, __clog_when__))

    public:
        static const me& get();

        using super::err;
        const me& err(stacker& s, const cmdErr& e) const;
    };
} // namespace by
