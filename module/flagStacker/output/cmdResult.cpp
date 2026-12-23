#include "flagStacker/output/cmdResult.hpp"

namespace by {
    BY(DEF_ME(cmdResult))

    me::cmdResult(nint state, const std::string& code, const std::string& message):
        _status(state), _code(code), _message(message) {}

    me me::success(const std::string& message) { return me(OK, "", message); }

    me me::failure(const std::string& code, const std::string& message) {
        return me(FAILED, code.empty() ? "FAILED" : code, message);
    }

    me me::invalidArgument(const std::string& message) { return me(INVALID_ARGUMENT, "INVALID_ARGUMENT", message); }

    me me::exit(nint status) { return me(status, "", ""); }

    nbool me::isOk() const { return _status == OK; }

    nint me::getStatus() const { return _status; }

    const std::string& me::getCode() const { return _code; }

    const std::string& me::getMessage() const { return _message; }

    me& me::addDetail(const stela& it) {
        _details.push_back(tstr<stela>(it));
        return *this;
    }

    const std::vector<tstr<stela>>& me::getDetails() const { return _details; }
} // namespace by
