#include "flagStacker/stacker.hpp"
#include "flagStacker/flag/formatFlag.hpp"
#include "flagStacker/flag/helpFlag.hpp"
#include "flagStacker/flag/verFlag.hpp"
#include "flagStacker/output/cmdErrCode.hpp"
#include "flagStacker/output/stelaReporter.hpp"
#include "flagStacker/output/textReporter.hpp"

#include <filesystem>

namespace by {

    BY(DEF_ME(stacker))

    namespace {
        nbool _isClustered(const std::string& arg) { return arg.size() > 2 && arg[0] == '-' && arg[1] != '-'; }
    }

    me::stacker(const std::string& name, const std::string& ver, const std::string& title):
        _name(name), _ver(ver), _title(title), _reporter(new textReporter()) {}

    me::~stacker() {
        for(auto f: _flags)
            delete f;
    }

    cmdRes me::take(flagArgs& a, std::ostream& out, std::ostream& err) {
        const cmdRes ret = take(a, *this);
        if(ret.isMatch()) _reporter->write(ret, out, err);
        return ret;
    }

    cmdRes me::take(flagArgs& a, stacker&) {
        std::vector<option> options;
        flag* cmd = _parse(a, options);
        _takeOptions(options, cmd);

        WHEN(_errs.size() > 0) .ret(cmdRes::invalidArgument(_errs));
        WHEN(!cmd) .ret(cmdRes::notMatch());
        return _takeCmd(*cmd, a);
    }

    flag* me::_parse(flagArgs& a, std::vector<option>& options) {
        flag* cmd = nullptr;
        for(size_t n = 0; n < a.size();) {
            flag* it = _findFlag(a[n]);
            if(!it) {
                reportErr(cmdErrCode::UNEXPECTED_ARG.with(a[n]));
                a.erase(a.begin() + n);
                continue;
            }

            _splitCluster(*it, a, n);
            const ncnt argCnt = it->countArgs(a, n, *this);
            if(argCnt < it->getArgCount()) {
                reportErr(cmdErrCode::MISSING_ARG.with(it->getName()));
                a.erase(a.begin() + n);
                continue;
            }

            if(it->isCmd()) {
                if(cmd) reportErr(cmdErrCode::MANY_COMMANDS.with(cmd->getName(), it->getName()));
                else cmd = it;
                n += 1 + argCnt;
                continue;
            }

            const auto begin = a.begin() + n;
            const auto end = begin + 1 + argCnt;
            options.push_back(option{it, flagArgs(begin, end)});
            a.erase(begin, end);
        }
        return cmd;
    }

    void me::_takeOptions(std::vector<option>& options, const flag* cmd) {
        for(option& opt: options) {
            if(cmd && !opt.it->isFor(*cmd)) {
                reportErr(cmdErrCode::UNUSED_OPTION.with(cmd->getName(), opt.args[0]));
                continue;
            }
            opt.it->take(opt.args, *this);
        }
    }

    cmdRes me::_takeCmd(flag& cmd, flagArgs& a) {
        try {
            cmdRes ret = cmd.take(a, *this);
            // it may have reported some rather than returned them.
            ret.getErrs().insert(ret.getErrs().end(), _errs.begin(), _errs.end());
            return ret;
        } catch(const std::filesystem::filesystem_error& e) {
            return cmdRes::failure(cmdErrCode::IO_ERROR.with(e.what()));
        }
    }

    void me::_splitCluster(const flag& it, flagArgs& a, size_t at) const {
        WHEN(!_isClustered(a[at]) || it.getArgCount() != 0 || !it.canTake(a[at].substr(0, 2))) .ret();
        const std::string rest = "-" + a[at].substr(2);
        a[at].resize(2);
        a.insert(a.begin() + at + 1, rest);
    }

    flag* me::_findFlag(const std::string& arg) const {
        for(flag* f: getFlags())
            WHEN(f->canTake(arg)) .ret(f);
        return nullptr;
    }

    nbool me::canTake(const std::string& pattern) const {
        for(const flag* f: getFlags())
            WHEN(f->canTake(pattern)) .ret(true);
        return false;
    }

    nbool me::isCmd() const { return false; }

    const flags& me::getFlags() const {
        WHEN(_flags.size() > 0) .ret(_flags);
        _initFlags(_flags);
        return _flags;
    }

    const std::string& me::getName() const { return _name; }

    const std::string& me::getVer() const { return _ver; }

    const std::string& me::getTitle() const { return _title; }

    nbool me::setReporter(const std::string& format) {
        std::unique_ptr<reporter> all[] = {std::make_unique<textReporter>(), std::make_unique<stelaReporter>()};
        for(auto& r: all)
            WHEN(format == r->getName()) .ret((_reporter.swap(r), true));
        reportErr(cmdErrCode::UNKNOWN_FORMAT.with(format));
        return false;
    }

    cmdErrs& me::getErrs() { return _errs; }

    void me::_initFlags(flags& tray) const {
        tray.push_back(new formatFlag());
        tray.push_back(new helpFlag());
        tray.push_back(new verFlag());
    }

    const cmdErr& me::reportErr(const cmdErr& it) {
        _errs.push_back(it);
        return _errs.back();
    }
} // namespace by
