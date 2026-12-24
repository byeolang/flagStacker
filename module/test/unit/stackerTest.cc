#include <flagStacker.hpp>
#include <gtest/gtest.h>
#include <filesystem>
#include <sstream>

using namespace by;
namespace fs = std::filesystem;

namespace {
    class listCmd: public command {
        BY(ME(listCmd, command))

    public:
        const nchar* getName() const override { return "list"; }

        const nchar* getDescription() const override { return "lists pods."; }

        cmdRes run(const flagArgs&, stacker&) override { return cmdRes::success("listed"); }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^list$"};
            return inner;
        }
    };

    class addCmd: public command {
        BY(ME(addCmd, command))

    public:
        const nchar* getName() const override { return "add <pod>"; }

        const nchar* getDescription() const override { return "adds a pod."; }

        ncnt getArgCount() const override { return 1; }

        cmdRes run(const flagArgs& tray, stacker&) override {
            if(tray[1] == "throw") throw fs::filesystem_error("no file", std::error_code());
            return cmdRes::success((isForced ? "replaced " : "added ") + tray[1] + from);
        }

    public:
        std::string from;
        nbool isForced = false;

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^add$"};
            return inner;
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

        nbool isFor(const command& cmd) const override { return &cmd == &_cmd; }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^--from$"};
            return inner;
        }

        res _onTake(const flagArgs& tray, stacker&) override {
            _cmd.from = " from " + tray[1];
            return MATCH;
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

        nbool isFor(const command& cmd) const override { return &cmd == &_cmd; }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^--force$"};
            return inner;
        }

        res _onTake(const flagArgs&, stacker&) override {
            _cmd.isForced = true;
            return MATCH;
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
        nint run(const flagArgs& a) {
            out.str("");
            err.str("");
            return podTool().run(a, out, err);
        }

        std::ostringstream out;
        std::ostringstream err;
    };
} // namespace

TEST_F(stackerTest, runsTheCommandWithOptionsAroundIt) {
    EXPECT_EQ(run({"--from", "here", "add", "hello", "--force"}), 0);
    EXPECT_EQ(out.str(), "replaced hello from here\n");
    EXPECT_EQ(run({"list"}), 0);
    EXPECT_EQ(out.str(), "listed\n");
}

TEST_F(stackerTest, anyBadArgumentKeepsTheCommandFromRunning) {
    const std::vector<flagArgs> all = {
        {},
        {"list", "--unknown"},
        {"list", "list"},
        {"add"},
        {"list", "--format", "json"},
        {"list", "--format"},
        {"list", "extra"}
    };
    for(const flagArgs& a: all) {
        EXPECT_EQ(run(a), 2);
        EXPECT_EQ(out.str(), "");
        EXPECT_NE(err.str(), "");
    }
}

TEST_F(stackerTest, refusesAnOptionTheCommandHasNoUseFor) {
    EXPECT_EQ(run({"list", "--force"}), 2);
    EXPECT_EQ(err.str(), "UNUSED_OPTION: `list` doesn't take --force\n");
    EXPECT_EQ(run({"--from", "here", "list"}), 2);
    EXPECT_EQ(err.str(), "UNUSED_OPTION: `list` doesn't take --from\n");
}

TEST_F(stackerTest, reportsEveryBadArgument) {
    EXPECT_EQ(run({"list", "--a", "--force", "--b", "--from"}), 2);
    EXPECT_EQ(out.str(), "");
    EXPECT_EQ(err.str(),
        "UNEXPECTED_ARG: unexpected argument: --a\n"
        "UNEXPECTED_ARG: unexpected argument: --b\n"
        "MISSING_ARG: missing argument: `--from <folder>`\n"
        "UNUSED_OPTION: `list` doesn't take --force\n"
        "UNUSED_OPTION: `list` doesn't take --from\n");
}

TEST_F(stackerTest, theLastOfARepeatedOptionWins) {
    EXPECT_EQ(run({"--format", "stela", "list", "--format", "text"}), 0);
    EXPECT_EQ(out.str(), "listed\n");
}

TEST_F(stackerTest, anArgumentMayStartWithAHyphen) {
    EXPECT_EQ(run({"add", "-1", "--from", "-"}), 0);
    EXPECT_EQ(out.str(), "added -1 from -\n");
}

TEST_F(stackerTest, anOptionIsNotAnArgument) {
    EXPECT_EQ(run({"add", "--force"}), 2);
    EXPECT_EQ(out.str(), "");
    EXPECT_EQ(err.str(), "MISSING_ARG: missing argument: `add <pod>`\n");
    EXPECT_EQ(run({"add", "hello", "--from", "--format", "stela"}), 2);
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

    EXPECT_EQ(anyTool().run({"add", "-1"}, out, err), 0);
    EXPECT_EQ(out.str(), "added -1\n");
    EXPECT_EQ(anyTool().run({"add", "--force"}, out, err), 2);
}

TEST_F(stackerTest, helpWinsOverAnythingElse) {
    const std::vector<flagArgs> all = {
        {"list", "--help"},
        {"--help", "list"},
        {"add", "--help"},
        {"add", "hello", "-h"},
        {"--help", "--force"},
        {"--unknown", "--help"},
        {"--help", "--help"}
    };
    for(const flagArgs& a: all) {
        EXPECT_EQ(run(a), 0);
        EXPECT_NE(out.str().find("Usage: pod "), std::string::npos);
        EXPECT_EQ(err.str(), "");
    }
}

TEST_F(stackerTest, onlyTheFirstPriorCommandRuns) {
    class priorCmd: public listCmd {
    public:
        nbool isPrior() const override { return true; }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^prior$"};
            return inner;
        }
    };

    class priorTool: public podTool {
    protected:
        void _initFlags(flags& tray) const override {
            podTool::_initFlags(tray);
            tray.push_back(new priorCmd());
        }
    };

    EXPECT_EQ(priorTool().run({"prior", "--help"}, out, err), 0);
    EXPECT_EQ(out.str(), "listed\n");
    out.str("");
    EXPECT_EQ(priorTool().run({"--help", "prior"}, out, err), 0);
    EXPECT_NE(out.str().find("Usage: pod "), std::string::npos);
    EXPECT_EQ(out.str().find("listed"), std::string::npos);
}

TEST_F(stackerTest, aMissingArgumentIsNotLeftForAnotherFlag) {
    EXPECT_EQ(run({"list", "--from"}), 2);
    EXPECT_EQ(err.str(),
        "MISSING_ARG: missing argument: `--from <folder>`\n"
        "UNUSED_OPTION: `list` doesn't take --from\n");
}

TEST_F(stackerTest, takeOnlyReads) {
    podTool cli;
    flagArgs a = {"--force", "list", "unknown", "add"};
    EXPECT_EQ(cli.take(a), flag::NOT_MATCH);
    EXPECT_EQ(a, (flagArgs{"unknown", "add"}));
    EXPECT_TRUE(cli.canTake("list"));
    EXPECT_FALSE(cli.canTake("unknown"));
}

TEST_F(stackerTest, aProgramWithoutCommandsRunsOnItsOwn) {
    class runner: public stacker {
    protected:
        cmdRes _onNoCommand() override { return cmdRes::exit(7); }
    };

    EXPECT_EQ(runner().run({}, out, err), 7);
    EXPECT_EQ(runner().run({"--format", "text"}, out, err), 7);
    EXPECT_EQ(out.str() + err.str(), "");
}

TEST_F(stackerTest, errorsKeepTheFormatWhereverItStands) {
    const std::vector<flagArgs> all = {
        {"unknown", "--format", "stela"},
        {"--format", "stela", "list", "extra"},
        {"add", "hello", "--format", "stela", "--from"}
    };
    for(const flagArgs& a: all) {
        EXPECT_EQ(run(a), 2);
        EXPECT_EQ(err.str(), "");
        EXPECT_NE(out.str().find("success := false"), std::string::npos);
    }
}

TEST_F(stackerTest, helpListsEveryFlagOnce) {
    EXPECT_EQ(run({"-h"}), 0);
    for(const nchar* name: {"list", "add <pod>", "--from <folder>", "--format <text|stela>", "--version"})
        EXPECT_NE(out.str().find(std::string("  ") + name + " "), std::string::npos) << name;
    EXPECT_NE(out.str().find("Usage: pod "), std::string::npos);
}

TEST_F(stackerTest, showsItsVersion) {
    EXPECT_EQ(run({"--version"}), 0);
    EXPECT_EQ(out.str(), "pod 1.2.3\n");
}

TEST_F(stackerTest, reportsAFilesystemError) {
    EXPECT_EQ(run({"add", "throw"}), 1);
    EXPECT_NE(err.str().find("IO_ERROR: "), std::string::npos);
}
