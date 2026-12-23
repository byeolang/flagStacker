#include "flagStacker/output/textReporter.hpp"

namespace by {

    BY(DEF_ME(textReporter))

    const nchar* me::getName() const { return "text"; }

    void me::write(const cmdResult& res, std::ostream& out, std::ostream& err) const {
        const std::string& msg = res.getMessage();
        const nbool ok = res.isOk();
        WHEN(msg.empty() && res.getCode().empty()) .ret();

        std::ostream& to = ok ? out : err;
        if(!ok) to << res.getCode() << ": ";
        to << msg;
        if(msg.empty() || msg.back() != '\n') to << "\n";
    }
}
