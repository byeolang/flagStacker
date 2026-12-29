#include <flagStacker.hpp>
#include <gtest/gtest.h>
#include <filesystem>
#include <sstream>

using namespace by;
namespace fs = std::filesystem;

namespace {
    class listCmd: public cmd {
        BY(ME(listCmd, cmd))

    public:
        const nchar* getName() const override { return "list"; }

        const nchar* getDescription() const override { return "lists pods."; }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^list$"};
            return inner;
        }

        cmdRes _onTake(const flagArgs&, stacker&) override { return cmdRes::success("listed"); }
    };

    class addCmd: public cmd {
        BY(ME(addCmd, cmd))

    public:
        const nchar* getName() const override { return "add <pod>"; }

        const nchar* getDescription() const override { return "adds a pod."; }

        ncnt getArgCount() const override { return 1; }

    public:
        std::string from;
        nbool isForced = false;

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^add$"};
            return inner;
        }

        cmdRes _onTake(const flagArgs& tray, stacker&) override {
            if(tray[1] == "throw") throw fs::filesystem_error("no file", std::error_code());
            return cmdRes::success((isForced ? "replaced " : "added ") + tray[1] + from);
        }
    };

    class fromFlag: public flag {
        BY(ME(fromFlag, flag))

    public:
        fromFlag(addCmd& cmd): _cmd(cmd) {}

    public:
        const nchar* getName() const override { return "--from <folder>"; }

        const nchar* getDescription() const override { return "where the pod is."; }

        ncnt getArgCount() const override { return 1; }

        nbool isFor(const flag& cmd) const override { return &cmd == &_cmd; }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^--from$"};
            return inner;
        }

        cmdRes _onTake(const flagArgs& tray, stacker&) override {
            _cmd.from = " from " + tray[1];
            return cmdRes::success();
        }

    private:
        addCmd& _cmd;
    };

    class forceFlag: public flag {
        BY(ME(forceFlag, flag))

    public:
        forceFlag(addCmd& cmd): _cmd(cmd) {}

    public:
        const nchar* getName() const override { return "--force"; }

        const nchar* getDescription() const override { return "replaces the pod."; }

        nbool isFor(const flag& cmd) const override { return &cmd == &_cmd; }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^--force$"};
            return inner;
        }

        cmdRes _onTake(const flagArgs&, stacker&) override {
            _cmd.isForced = true;
            return cmdRes::success();
        }

    private:
        addCmd& _cmd;
    };

    class podTool: public stacker {
        BY(ME(podTool, stacker))

    public:
        podTool(): super("pod", "1.2.3", "pod - a tool") {}

    protected:
        void _initFlags(flags& tray) const override {
            auto* add = new addCmd();
            tray.push_back(new listCmd());
            tray.push_back(add);
            tray.push_back(new fromFlag(*add));
            tray.push_back(new forceFlag(*add));
            super::_initFlags(tray);
        }
    };

    struct stackerTest: public testing::Test {
        nint take(const flagArgs& a) { return take(podTool(), a); }

        nint take(stacker&& s, flagArgs a) {
            out.str("");
            err.str("");
            return s.take(a, out, err).getStatus();
        }

        std::ostringstream out;
        std::ostringstream err;
    };
} // namespace

TEST_F(stackerTest, takesTheCommandAfterOptionsAroundIt) {
    EXPECT_EQ(take({"--from", "here", "add", "hello", "--force"}), 0);
    EXPECT_EQ(out.str(), "replaced hello from here\n");
    EXPECT_EQ(take({"list"}), 0);
    EXPECT_EQ(out.str(), "listed\n");
}

TEST_F(stackerTest, anyBadArgumentKeepsTheCommandFromBeingTaken) {
    const std::vector<flagArgs> all = {
        {"list", "--unknown"},
        {"list", "list"},
        {"add"},
        {"list", "--format", "json"},
        {"list", "--format"},
        {"list", "extra"}
    };
    for(const flagArgs& a: all) {
        EXPECT_EQ(take(a), 2);
        EXPECT_EQ(out.str(), "");
        EXPECT_NE(err.str(), "");
    }
}

TEST_F(stackerTest, refusesAnOptionTheCommandHasNoUseFor) {
    EXPECT_EQ(take({"list", "--force"}), 2);
    EXPECT_EQ(err.str(), "UNUSED_OPTION: `list` doesn't take --force\n");
    EXPECT_EQ(take({"--from", "here", "list"}), 2);
    EXPECT_EQ(err.str(), "UNUSED_OPTION: `list` doesn't take --from\n");
}

TEST_F(stackerTest, neverTakesAnOptionTheCommandHasNoUseFor) {
    static int taken = 0;

    class countFlag: public forceFlag {
    public:
        using forceFlag::forceFlag;

    protected:
        cmdRes _onTake(const flagArgs&, stacker&) override {
            taken++;
            return cmdRes::success();
        }
    };

    class countTool: public stacker {
    protected:
        void _initFlags(flags& tray) const override {
            auto* add = new addCmd();
            tray.push_back(new countFlag(*add));
            tray.push_back(add);
            tray.push_back(new listCmd());
        }
    };

    EXPECT_EQ(take(countTool(), {"--force", "list"}), 2);
    EXPECT_EQ(take(countTool(), {"list", "--force"}), 2);
    EXPECT_EQ(taken, 0);
    EXPECT_EQ(take(countTool(), {"--force", "add", "hello"}), 0);
    EXPECT_EQ(taken, 1);
}

TEST_F(stackerTest, reportsEveryBadArgument) {
    EXPECT_EQ(take({"list", "--a", "--force", "--b", "--from"}), 2);
    EXPECT_EQ(out.str(), "");
    EXPECT_EQ(err.str(),
        "UNEXPECTED_ARG: unexpected argument: --a\n"
        "UNEXPECTED_ARG: unexpected argument: --b\n"
        "MISSING_ARG: missing argument: `--from <folder>`\n"
        "UNUSED_OPTION: `list` doesn't take --force\n");
}

TEST_F(stackerTest, theLastOfARepeatedOptionWins) {
    EXPECT_EQ(take({"--format", "stela", "list", "--format", "text"}), 0);
    EXPECT_EQ(out.str(), "listed\n");
}

TEST_F(stackerTest, anArgumentMayStartWithAHyphen) {
    EXPECT_EQ(take({"add", "-1", "--from", "-"}), 0);
    EXPECT_EQ(out.str(), "added -1 from -\n");
}

TEST_F(stackerTest, anOptionIsNotAnArgument) {
    EXPECT_EQ(take({"add", "--force"}), 2);
    EXPECT_EQ(out.str(), "");
    EXPECT_EQ(err.str(), "MISSING_ARG: missing argument: `add <pod>`\n");
    EXPECT_EQ(take({"add", "hello", "--from", "--format", "stela"}), 2);
    EXPECT_NE(out.str().find("missing argument"), std::string::npos);
}

TEST_F(stackerTest, aFlagTakingAnythingMakesNoValueAnOption) {
    class anyFlag: public listCmd {
    protected:
        const strings& _getRegExpr() const override {
            static strings inner{".*"};
            return inner;
        }
    };

    class anyTool: public podTool {
    protected:
        void _initFlags(flags& tray) const override {
            podTool::_initFlags(tray);
            tray.push_back(new anyFlag());
        }
    };

    EXPECT_EQ(take(anyTool(), {"add", "-1"}), 0);
    EXPECT_EQ(out.str(), "added -1\n");
    EXPECT_EQ(take(anyTool(), {"add", "--force"}), 2);
}

TEST_F(stackerTest, refusesASecondCommand) {
    EXPECT_EQ(take({"list", "add", "hello"}), 2);
    EXPECT_EQ(out.str(), "");
    EXPECT_EQ(err.str(), "MANY_COMMANDS: give one command at a time: list and add <pod> found\n");
}

TEST_F(stackerTest, helpIsACommandLikeAnyOther) {
    EXPECT_EQ(take({"--help", "--format", "text"}), 0);
    EXPECT_NE(out.str().find("Usage: pod "), std::string::npos);

    const std::vector<flagArgs> all = {
        {"list",      "--help"},
        {"--help",    "list"  },
        {"add",       "--help"},
        {"--unknown", "--help"},
        {"--help",    "--help"}
    };
    for(const flagArgs& a: all) {
        EXPECT_EQ(take(a), 2);
        EXPECT_EQ(out.str(), "");
    }
}

TEST_F(stackerTest, anArgumentNamedLikeACommandIsNotOne) {
    EXPECT_EQ(take({"add", "list", "--from", "add"}), 0);
    EXPECT_EQ(out.str(), "added list from add\n");
    EXPECT_EQ(take({"--from", "list", "add", "add"}), 0);
    EXPECT_EQ(out.str(), "added add from list\n");
}

TEST_F(stackerTest, findsACommandAmongClusteredOptions) {
    class quietFlag: public formatFlag {
    public:
        const nchar* getName() const override { return "-q"; }

        ncnt getArgCount() const override { return 0; }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^-q"};
            return inner;
        }

        cmdRes _onTake(const flagArgs&, stacker& s) override {
            s.setReporter("stela");
            return cmdRes::success();
        }
    };

    class quietTool: public podTool {
    protected:
        void _initFlags(flags& tray) const override {
            podTool::_initFlags(tray);
            tray.push_back(new quietFlag());
        }
    };

    EXPECT_EQ(take(quietTool(), {"-qh"}), 0);
    EXPECT_NE(out.str().find("success := true"), std::string::npos);
    EXPECT_NE(out.str().find("Usage: pod "), std::string::npos);
    EXPECT_EQ(take(quietTool(), {"list", "-qh"}), 2);
    EXPECT_NE(out.str().find("MANY_COMMANDS"), std::string::npos);
}

TEST_F(stackerTest, clusteredOptionsAreLikeSeparateOnes) {
    class shortForce: public forceFlag {
    public:
        using forceFlag::forceFlag;

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^-f"};
            return inner;
        }
    };

    class shortFrom: public fromFlag {
    public:
        using fromFlag::fromFlag;

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^-r$"};
            return inner;
        }
    };

    class shortTool: public stacker {
    protected:
        void _initFlags(flags& tray) const override {
            auto* add = new addCmd();
            tray.push_back(add);
            tray.push_back(new shortForce(*add));
            tray.push_back(new shortFrom(*add));
            stacker::_initFlags(tray);
        }
    };

    EXPECT_EQ(take(shortTool(), {"-fr", "here", "add", "-12"}), 0);
    EXPECT_EQ(out.str(), "replaced -12 from here\n");
    EXPECT_EQ(take(shortTool(), {"add", "x", "-rhere"}), 2);
    EXPECT_EQ(err.str(), "UNEXPECTED_ARG: unexpected argument: -rhere\n");
    EXPECT_EQ(take(shortTool(), {"-fh"}), 2);
    EXPECT_EQ(err.str(), "UNUSED_OPTION: `-h, --help` doesn't take -f\n");
    EXPECT_EQ(take(shortTool(), {"-r", "-fh", "-r", "-h"}), 2);
    EXPECT_NE(err.str().find("MANY_COMMANDS"), std::string::npos);
}

TEST_F(stackerTest, aFlagOfAllArgsLeavesNoneToOthers) {
    class restCmd: public listCmd {
    public:
        ncnt getArgCount() const override { return ALL_ARGS; }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{".*"};
            return inner;
        }

        cmdRes _onTake(const flagArgs& tray, stacker&) override {
            std::string all;
            for(const std::string& a: tray)
                all += a + ";";
            return cmdRes::success(all);
        }
    };

    class restTool: public podTool {
    protected:
        void _initFlags(flags& tray) const override {
            podTool::_initFlags(tray);
            tray.push_back(new restCmd());
        }
    };

    EXPECT_EQ(take(restTool(), {"-xyz", "list", "--help", "--force"}), 0);
    EXPECT_EQ(out.str(), "-xyz;list;--help;--force;\n");
    EXPECT_EQ(take(restTool(), {"list"}), 0);
    EXPECT_EQ(out.str(), "listed\n");
}

TEST_F(stackerTest, aMissingArgumentIsNotLeftForAnotherFlag) {
    EXPECT_EQ(take({"list", "--from"}), 2);
    EXPECT_EQ(err.str(), "MISSING_ARG: missing argument: `--from <folder>`\n");
    EXPECT_EQ(take({"add", "--force", "--bad", "list"}), 2);
    EXPECT_EQ(err.str(),
        "MISSING_ARG: missing argument: `add <pod>`\n"
        "UNEXPECTED_ARG: unexpected argument: --bad\n"
        "UNUSED_OPTION: `list` doesn't take --force\n");
}

TEST_F(stackerTest, leavesOnlyTheCommand) {
    podTool cli;
    flagArgs a = {"--force", "add", "hello", "unknown", "--from", "here", "--b"};
    EXPECT_EQ(cli.take(a, out, err).getStatus(), 2);
    EXPECT_EQ(a, (flagArgs{"add", "hello"}));
    EXPECT_TRUE(cli.canTake("list"));
    EXPECT_FALSE(cli.canTake("unknown"));
}

TEST_F(stackerTest, withoutACommandTheProgramGoesOn) {
    const std::vector<flagArgs> all = {
        {},
        {"--force"},
        {"--format", "stela"}
    };
    for(flagArgs a: all) {
        EXPECT_FALSE(podTool().take(a, out, err).isMatch());
        EXPECT_EQ(out.str() + err.str(), "");
    }
    EXPECT_EQ(take({"--unknown"}), 2);
    EXPECT_NE(err.str(), "");
}

TEST_F(stackerTest, reportsWhatAnOptionReported) {
    class badFlag: public forceFlag {
    public:
        using forceFlag::forceFlag;

    protected:
        cmdRes _onTake(const flagArgs&, stacker& s) override {
            s.reportErr(cmdErr("BAD", "bad option"));
            return cmdRes::success();
        }
    };

    class badTool: public stacker {
    protected:
        void _initFlags(flags& tray) const override {
            auto* add = new addCmd();
            tray.push_back(add);
            tray.push_back(new badFlag(*add));
        }
    };

    EXPECT_EQ(take(badTool(), {"add", "hello", "--force"}), 2);
    EXPECT_EQ(out.str(), "");
    EXPECT_EQ(err.str(), "BAD: bad option\n");
}

TEST_F(stackerTest, reportsWhatACommandReported) {
    class reportCmd: public listCmd {
    protected:
        cmdRes _onTake(const flagArgs&, stacker& s) override {
            s.reportErr(cmdErr("BAD", "bad list"));
            return cmdRes::success();
        }
    };

    class badTool: public stacker {
    protected:
        void _initFlags(flags& tray) const override { tray.push_back(new reportCmd()); }
    };

    EXPECT_EQ(take(badTool(), {"list"}), 1);
    EXPECT_EQ(err.str(), "BAD: bad list\n");
}

TEST_F(stackerTest, errorsKeepTheFormatWhereverItStands) {
    const std::vector<flagArgs> all = {
        {"unknown", "--format", "stela"},
        {"--format", "stela", "list", "extra"},
        {"add", "hello", "--format", "stela", "--from"}
    };
    for(const flagArgs& a: all) {
        EXPECT_EQ(take(a), 2);
        EXPECT_EQ(err.str(), "");
        EXPECT_NE(out.str().find("success := false"), std::string::npos);
    }
}

TEST_F(stackerTest, helpListsEveryFlagOnce) {
    EXPECT_EQ(take({"-h"}), 0);
    for(const nchar* name: {"list", "add <pod>", "--from <folder>", "--format <text|stela>", "--version"})
        EXPECT_NE(out.str().find(std::string("  ") + name + " "), std::string::npos) << name;
    EXPECT_NE(out.str().find("Usage: pod "), std::string::npos);
}

TEST_F(stackerTest, showsItsVersion) {
    EXPECT_EQ(take({"--version"}), 0);
    EXPECT_EQ(out.str(), "pod 1.2.3\n");
}

TEST_F(stackerTest, reportsAFilesystemError) {
    EXPECT_EQ(take({"add", "throw"}), 1);
    EXPECT_NE(err.str().find("IO_ERROR: "), std::string::npos);
}
