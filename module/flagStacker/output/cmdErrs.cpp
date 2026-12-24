#include "flagStacker/output/cmdErrs.hpp"

namespace by {

    BY(DEF_ME(cmdErrs))

    const cmdErr& me::operator[](nidx n) const { return _errs[n]; }

    const cmdErr& me::add(const cmdErr& it) {
        _errs.push_back(it);
        return _errs.back();
    }

    ncnt me::len() const { return static_cast<ncnt>(_errs.size()); }

    std::vector<cmdErr>::const_iterator me::begin() const { return _errs.begin(); }

    std::vector<cmdErr>::const_iterator me::end() const { return _errs.end(); }
} // namespace by
