#include "flagStacker/output/cmdErr.hpp"

namespace by {

    BY(DEF_ME(cmdErr))

    me::cmdErr(const std::string& code, const std::string& msg): _code(code), _msg(msg) {}

    const std::string& me::getCode() const { return _code; }

    const std::string& me::getMsg() const { return _msg; }

    me me::_fill(const strings& vals) const {
        const std::string slot = "%s";
        me ret(*this);
        size_t at = 0;
        for(const std::string& val: vals) {
            at = ret._msg.find(slot, at);
            WHEN(at == std::string::npos) .ret(ret);
            ret._msg.replace(at, slot.size(), val);
            // a value may hold `%s` too.
            at += val.size();
        }
        return ret;
    }
} // namespace by
