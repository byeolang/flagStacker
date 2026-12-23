#include "flagStacker/stacker.hpp"
#include "flagStacker/flag/formatFlag.hpp"
#include "flagStacker/flag/helpFlag.hpp"
#include "flagStacker/flag/verFlag.hpp"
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
        const cmdResult res = work(a);
        _reporter->write(res, out, err);
        return res.getStatus();
    }

    cmdResult me::work(const flagArgs& a) {
        flagArgs rest(a);
        res r = NOT_MATCH;
        while((r = take(rest)) == NOT_MATCH) {
            setError("unexpected argument: " + rest[0]);
            rest.erase(rest.begin());
        }
        WHEN(!_checkFlags()) .ret(cmdResult::invalidArgument(_error));
        WHEN(r == EXIT_PROGRAM) .ret(cmdResult::success());
        WHEN(!_command) .ret(_onNoCommand());

        try {
            return _command->run(_tray, *this);
        } catch(const std::filesystem::filesystem_error& e) { return cmdResult::failure("IO_ERROR", e.what()); }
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
        WHEN(_command && !cmd.isPrior()) .ret(setError("give one command at a time"));
        _command = &cmd;
        _tray = tray;
        return true;
    }

    nbool me::setReporter(const std::string& format) {
        std::unique_ptr<reporter> all[] = {std::make_unique<textReporter>(), std::make_unique<stelaReporter>()};
        for(auto& r: all)
            WHEN(format == r->getName()) .ret((_reporter.swap(r), true));
        return setError("unknown output format: " + format);
    }

    nbool me::setError(const std::string& msg) {
        if(_error.empty()) _error = msg;
        return false;
    }

    void me::_initFlags(flags& tray) const {
        tray.push_back(new formatFlag());
        tray.push_back(new helpFlag());
        tray.push_back(new verFlag());
    }

    cmdResult me::_onNoCommand() { return cmdResult::invalidArgument("missing command"); }

    nbool me::_checkFlags() {
        WHEN(_command && _command->isPrior()) .ret(true);

        if(_command)
            for(const taken& t: _takens)
                if(!t.by->isFor(*_command)) setError("`" + _tray[0] + "` doesn't take " + t.name);
        return _error.empty();
    }
} // namespace by
