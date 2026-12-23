#include "flagStacker/flag/helpFlag.hpp"
#include "flagStacker/stacker.hpp"

#include <iomanip>
#include <sstream>

namespace by {

    BY(DEF_ME(helpFlag))

    const nchar* me::getName() const { return "-h, --help"; }

    const nchar* me::getDescription() const { return "this help."; }

    nbool me::isPrior() const { return true; }

    const strings& me::_getRegExpr() const {
        static strings inner{"^-h", "^--help$"};
        return inner;
    }

    std::string me::_getHeader(const stacker& s) const {
        const std::string usage = "Usage: " + s.getName() + " <command> [<options>]\n";
        return s.getTitle().empty() ? usage : s.getTitle() + "\n" + usage;
    }

    cmdResult me::run(const flagArgs&, stacker& s) {
        std::stringstream ss;
        ss << _getHeader(s);
        for(const flag* f: s.getFlags())
            ss << "  " << std::left << std::setw(24) << f->getName() << f->getDescription() << "\n";
        return cmdResult::success(ss.str());
    }
}
