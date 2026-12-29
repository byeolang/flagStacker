#include "flagStacker/common/when.hpp"
#include "flagStacker/stacker.hpp"

namespace by {
    BY(DEF_ME(__WHEN_OBJECT__))

    const me& me::get() {
        static me inner;
        return inner;
    }

    const me& me::err(stacker& s, const cmdErr& e) const {
        s.reportErr(e);
        return *this;
    }
} // namespace by
