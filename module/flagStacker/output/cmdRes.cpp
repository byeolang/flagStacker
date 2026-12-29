#include "flagStacker/output/cmdRes.hpp"

namespace by {
    BY(DEF_ME(cmdRes))

    me::cmdRes(nint state, const std::string& msg): _status(state), _msg(msg) {}

    me me::success(const std::string& msg) { return me(OK, msg); }

    me me::failure(const cmdErr& err) {
        me ret(FAILED);
        ret._errs.push_back(err);
        return ret;
    }

    me me::notMatch() { return me(NOT_MATCH); }

    me me::invalidArgument(const cmdErr& err) {
        me ret(INVALID_ARGUMENT);
        ret._errs.push_back(err);
        return ret;
    }

    me me::invalidArgument(const cmdErrs& errs) {
        me ret(INVALID_ARGUMENT);
        ret._errs = errs;
        return ret;
    }

    me me::exit(nint status) { return me(status); }

    nbool me::isOk() const { return getStatus() == OK; }

    nbool me::isMatch() const { return getStatus() != NOT_MATCH; }

    nint me::getStatus() const { return _status == OK && _errs.size() > 0 ? FAILED : _status; }

    const std::string& me::getMsg() const { return _msg; }

    cmdErrs& me::getErrs() { return _errs; }

    me& me::addDetail(const stela& it) {
        _details.push_back(tstr<stela>(it));
        return *this;
    }

    const std::vector<tstr<stela>>& me::getDetails() const { return _details; }
} // namespace by
