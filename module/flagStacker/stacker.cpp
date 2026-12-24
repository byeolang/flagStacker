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

    me::stacker(const std::string& name, const std::string& ver, const std::string& title):
        _name(name), _ver(ver), _title(title), _reporter(new textReporter()) {}

    me::~stacker() {
        for(auto f: _flags)
            delete f;
    }

    nint me::run(const flagArgs& a, std::ostream& out, std::ostream& err) {
        const cmdRes res = work(a);
        _reporter->write(res, out, err);
        return res.getStatus();
    }

    cmdRes me::work(const flagArgs& a) {
        flagArgs rest(a);
        res r = NOT_MATCH;
        while((r = take(rest)) == NOT_MATCH) {
            getErrs().add(cmdErrCode::UNEXPECTED_ARG.with(rest[0]));
            rest.erase(rest.begin());
        }
        WHEN(!_checkFlags()) .ret(cmdRes::invalidArgument(_errs));
        WHEN(r == EXIT_PROGRAM) .ret(cmdRes::success());
        WHEN(!_command) .ret(_onNoCommand());

        try {
            return _command->run(_tray, *this);
        } catch(const std::filesystem::filesystem_error& e) {
            return cmdRes::failure(cmdErrCode::IO_ERROR.with(e.what()));
        }
    }

    me::res me::take(flagArgs& a) { return take(a, *this); }

    me::res me::take(flagArgs& a, stacker&) {
        while(a.size() > 0) {
            res r = NOT_MATCH;
            const std::string name = a[0];
            for(flag* f: getFlags()) {
                r = f->take(a, *this);
                if(r == NOT_MATCH) continue;
                _takens.push_back({f, name});
                WHEN(r == EXIT_PROGRAM) .ret(r);
                break;
            }
            WHEN(r == NOT_MATCH) .ret(r); // if all flags couldn't match the first argument.
        }

        return MATCH;
    }

    nbool me::canTake(const std::string& pattern) const {
        for(const flag* f: getFlags())
            WHEN(f->canTake(pattern)) .ret(true);
        return false;
    }

    const flags& me::getFlags() const {
        WHEN(_flags.size() > 0) .ret(_flags);
        _initFlags(_flags);
        return _flags;
    }

    const std::string& me::getName() const { return _name; }

    const std::string& me::getVer() const { return _ver; }

    const std::string& me::getTitle() const { return _title; }

    nbool me::setCommand(command& cmd, const flagArgs& tray) {
        WHEN(_command && _command->isPrior()) .ret(true);
        WHEN(_command && !cmd.isPrior()) .ret((getErrs().add(cmdErrCode::MANY_COMMANDS), false));
        _command = &cmd;
        _tray = tray;
        return true;
    }

    nbool me::setReporter(const std::string& format) {
        std::unique_ptr<reporter> all[] = {std::make_unique<textReporter>(), std::make_unique<stelaReporter>()};
        for(auto& r: all)
            WHEN(format == r->getName()) .ret((_reporter.swap(r), true));
        getErrs().add(cmdErrCode::UNKNOWN_FORMAT.with(format));
        return false;
    }

    cmdErrs& me::getErrs() { return _errs; }

    void me::_initFlags(flags& tray) const {
        tray.push_back(new formatFlag());
        tray.push_back(new helpFlag());
        tray.push_back(new verFlag());
    }

    cmdRes me::_onNoCommand() { return cmdRes::invalidArgument(cmdErrCode::NO_COMMAND); }

    nbool me::_checkFlags() {
        WHEN(_command && _command->isPrior()) .ret(true);

        if(_command)
            for(const taken& t: _takens)
                if(!t.by->isFor(*_command)) getErrs().add(cmdErrCode::UNUSED_OPTION.with(_tray[0], t.name));
        return _errs.len() <= 0;
    }
} // namespace by
