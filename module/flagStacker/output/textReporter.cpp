#include "flagStacker/output/textReporter.hpp"

namespace by {

    BY(DEF_ME(textReporter))

    namespace {
        void _writeLine(std::ostream& to, const std::string& msg) {
            to << msg;
            if(msg.empty() || msg.back() != '\n') to << "\n";
        }
    }

    const nchar* me::getName() const { return "text"; }

    void me::write(const cmdRes& res, std::ostream& out, std::ostream& err) const {
        const std::string& msg = res.getMessage();
        if(!msg.empty()) _writeLine(out, msg);
        for(const cmdErr& e: res.getErrs())
            _writeLine(err, e.getCode() + ": " + e.getMsg());
    }
}
