#include "flagStacker/flag/flag.hpp"
#include "flagStacker/stacker.hpp"
#include <regex>

namespace by {
    typedef flag me;

    namespace {
        nbool _isOption(const std::string& arg, const stacker& s) {
            WHEN(arg.empty() || arg[0] != '-') .ret(false);
            // a flag taking even a bare hyphen takes anything, so it tells nothing about arg.
            for(const flag* f: s.getFlags())
                WHEN(f->canTake(arg) && !f->canTake("-")) .ret(true);
            return false;
        }
    }

    ncnt me::countArgs(const flagArgs& a, size_t at, const stacker& s) const {
        const size_t left = a.size() - at - 1;
        const ncnt argCnt = getArgCount();
        WHEN(argCnt == ALL_ARGS) .ret(static_cast<ncnt>(left));
        WHEN(left < static_cast<size_t>(argCnt)) .ret(0);
        // an option of the program isn't a value: `add --help` must not add `--help`.
        for(ncnt n = 1; n <= argCnt; n++)
            WHEN(_isOption(a[at + n], s)) .ret(0);
        return argCnt;
    }

    cmdRes me::take(flagArgs& a, stacker& s) { return _onTake(a, s); }

    nbool me::canTake(const std::string& pattern) const {
        for(const std::string& match: _getRegExpr()) {
            std::regex re(match);
            WHEN(std::regex_search(pattern, re)) .ret(true);
        }

        return false;
    }

    nbool me::isCmd() const { return false; }

    ncnt me::getArgCount() const { return 0; }

    nbool me::isFor(const flag&) const { return true; }
} // namespace by
