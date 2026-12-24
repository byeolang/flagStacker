#include "flagStacker/output/cmdRes.hpp"

namespace by {
    BY(DEF_ME(cmdRes))

    me::cmdRes(nint state, const std::string& message): _status(state), _message(message) {}

    me me::success(const std::string& message) { return me(OK, message); }

    me me::failure(const cmdErr& err) {
        me ret(FAILED);
        ret._errs.add(err);
        return ret;
    }

    me me::invalidArgument(const cmdErr& err) {
        me ret(INVALID_ARGUMENT);
        ret._errs.add(err);
        return ret;
    }

    me me::invalidArgument(const cmdErrs& errs) {
        me ret(INVALID_ARGUMENT);
        ret._errs = errs;
        return ret;
    }

    me me::exit(nint status) { return me(status); }

    nbool me::isOk() const { return getStatus() == OK; }

    nint me::getStatus() const { return _status == OK && _errs.len() > 0 ? FAILED : _status; }

    const std::string& me::getMessage() const { return _message; }

    cmdErrs& me::getErrs() { return _errs; }

    me& me::addDetail(const stela& it) {
        _details.push_back(tstr<stela>(it));
        return *this;
    }

    const std::vector<tstr<stela>>& me::getDetails() const { return _details; }
} // namespace by
