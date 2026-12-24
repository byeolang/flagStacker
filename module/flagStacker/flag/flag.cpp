#include "flagStacker/flag/flag.hpp"
#include "flagStacker/output/cmdErrCode.hpp"
#include "flagStacker/stacker.hpp"
#include <regex>

namespace by {
    typedef flag me;

    namespace {
        nbool _isOptionClustered(const std::string& arg) { return arg.size() > 2 && arg[0] == '-' && arg[1] != '-'; }

        nbool _isOption(const std::string& arg, const stacker& s) {
            WHEN(arg.empty() || arg[0] != '-') .ret(false);
            // a flag taking even a bare hyphen takes anything, so it tells nothing about arg.
            for(const flag* f: s.getFlags())
                WHEN(f->canTake(arg) && !f->canTake("-")) .ret(true);
            return false;
        }

        nbool _hasArgs(const flagArgs& a, ncnt count, const stacker& s) {
            WHEN(a.size() < count + 1) .ret(false);
            // an option of the program isn't a value: `add --help` must not add `--help`.
            for(int n = 1; n < 1 + count; n++)
                WHEN(_isOption(a[n], s)) .ret(false);
            return true;
        }
    }

    ncnt me::_parseOption(flagArgs& a, flagArgs& tray, stacker& s) const {
        const std::string& arg = a[0];
        ncnt deleteOptionCnt = 0;
        WHEN(!canTake(arg)) .ret(0);

        std::string matchedArg = arg;
        deleteOptionCnt = 1;

        // check option clustring:
        if(_isOptionClustered(arg)) {
            WHEN(getArgCount() > 0) .ret(0);

            // previous pushed argument will be removed after execution.
            // so, add additional argument with rest of string using `-[\w]` at the begin.
            // I confimred that length is more than 2 in `isOptionClustered()`
            matchedArg = std::string("-") + arg[1];
            a.push_back(std::string("-" + arg.substr(2)));
        }

        tray.push_back(matchedArg);

        // handle option arguments:
        // without them it's still taken: left behind, a flag matching anything would read the name as its own.
        WHEN(!_hasArgs(a, getArgCount(), s))
            .ret((s.getErrs().add(cmdErrCode::MISSING_ARG.with(getName())), tray.clear(), 1));
        deleteOptionCnt += getArgCount();
        for(int n = 1; n < 1 + getArgCount(); n++)
            tray.push_back(a[n]);
        return deleteOptionCnt;
    }

    me::res me::take(flagArgs& a, stacker& s) {
        flagArgs tray;

        ncnt deleteOptionCnt = _parseOption(a, tray, s);
        WHEN(deleteOptionCnt <= 0) .ret(NOT_MATCH);

        res res = tray.empty() ? MATCH : _onTake(tray, s);
        _delArgs(a, deleteOptionCnt);
        return res;
    }

    nbool me::canTake(const std::string& pattern) const {
        for(const std::string& match: _getRegExpr()) {
            std::regex re(match);
            WHEN(std::regex_search(pattern, re)) .ret(true);
        }

        return false;
    }

    ncnt me::getArgCount() const { return 0; }

    nbool me::isFor(const command&) const { return true; }

    void me::_delArgs(flagArgs& a, ncnt deleteOptionCnt) const {
        // remove del in reverse order.
        for(int n = deleteOptionCnt - 1; n >= 0; n--)
            a.erase(a.begin() + n);
    }
} // namespace by
