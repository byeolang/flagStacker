#include <flagStacker.hpp>
#include <gtest/gtest.h>
#include <sstream>

using namespace by;
namespace fs = std::filesystem;

namespace {
    class listCmd: public command {
        BY(ME(listCmd, command))

    public:
        const nchar* getName() const override { return "list"; }

        const nchar* getDescription() const override { return "lists pods."; }

        cmdResult run(const flagArgs&, stacker&) override { return cmdResult::success("listed"); }

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^list$"};
            return inner;
        }
    };

    class addCmd: public command {
        BY(ME(addCmd, command))

    public:
        addCmd(const dryRunFlag& dryRun): _dryRun(dryRun) {}

    public:
        const nchar* getName() const override { return "add <pod>"; }

        const nchar* getDescription() const override { return "adds a pod."; }

        ncnt getArgCount() const override { return 1; }

        nbool canPreview() const override { return true; }

        cmdResult run(const flagArgs& tray, stacker&) override {
            if(tray[1] == "throw") throw fs::filesystem_error("no file", std::error_code());
            return cmdResult::success((_dryRun.isOn() ? "would add " : "added ") + tray[1] + from);
        }

    public:
        std::string from;

    protected:
        const strings& _getRegExpr() const override {
            static strings inner{"^add$"};
            return inner;
        }

    private:
        const dryRunFlag& _dryRun;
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

    class podTool: public stacker {
        BY(ME(podTool, stacker))

    public:
        podTool(): super("pod", "1.2.3", "pod - a tool") {}

    protected:
        void _initFlags(flags& tray) const override {
            auto* dryRun = new dryRunFlag();
            auto* add = new addCmd(*dryRun);
            tray.push_back(new listCmd());
            tray.push_back(add);
            tray.push_back(new fromFlag(*add));
            tray.push_back(new projectFlag());
            tray.push_back(dryRun);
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
    EXPECT_EQ(run({"--from", "here", "add", "hello", "--dry-run"}), 0);
    EXPECT_EQ(out.str(), "would add hello from here\n");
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
        {"list", "extra"},
        {"list", "--project", ""}
    };
    for(const flagArgs& a: all) {
        EXPECT_EQ(run(a), 2);
        EXPECT_EQ(out.str(), "");
        EXPECT_NE(err.str().find("INVALID_ARGUMENT: "), std::string::npos);
    }
}

TEST_F(stackerTest, refusesAnOptionTheCommandHasNoUseFor) {
    EXPECT_EQ(run({"list", "--dry-run"}), 2);
    EXPECT_EQ(err.str(), "INVALID_ARGUMENT: `list` doesn't take --dry-run\n");
    EXPECT_EQ(run({"--from", "here", "list"}), 2);
    EXPECT_EQ(err.str(), "INVALID_ARGUMENT: `list` doesn't take --from\n");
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
    EXPECT_EQ(run({"add", "--dry-run"}), 2);
    EXPECT_EQ(out.str(), "");
    EXPECT_EQ(err.str(), "INVALID_ARGUMENT: missing argument: `add <pod>`\n");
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
    EXPECT_EQ(anyTool().run({"add", "--dry-run"}, out, err), 2);
}

TEST_F(stackerTest, helpWinsOverAnythingElse) {
    const std::vector<flagArgs> all = {
        {"list", "--help"},
        {"--help", "list"},
        {"add", "--help"},
        {"add", "hello", "-h"},
        {"--help", "--dry-run"},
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
    EXPECT_EQ(err.str(), "INVALID_ARGUMENT: missing argument: `--from <folder>`\n");
}

TEST_F(stackerTest, takeOnlyReads) {
    podTool cli;
    flagArgs a = {"--dry-run", "list", "unknown", "add"};
    EXPECT_EQ(cli.take(a), flag::NOT_MATCH);
    EXPECT_EQ(a, (flagArgs{"unknown", "add"}));
    EXPECT_TRUE(cli.canTake("list"));
    EXPECT_FALSE(cli.canTake("unknown"));
}

TEST_F(stackerTest, aProgramWithoutCommandsRunsOnItsOwn) {
    class runner: public stacker {
    protected:
        cmdResult _onNoCommand() override { return cmdResult::exit(7); }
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

TEST_F(stackerTest, projectAndDryRunAreOnlyForProgramsAddingThem) {
    stacker bare("bare", "1.0.0", "bare - no commands");
    EXPECT_EQ(bare.run({"--help"}, out, err), 0);
    EXPECT_NE(out.str().find("--format"), std::string::npos);
    EXPECT_EQ(out.str().find("--project"), std::string::npos);
    EXPECT_EQ(out.str().find("--dry-run"), std::string::npos);
}

TEST_F(stackerTest, showsItsVersion) {
    EXPECT_EQ(run({"--version"}), 0);
    EXPECT_EQ(out.str(), "pod 1.2.3\n");
}

TEST_F(stackerTest, reportsAFilesystemError) {
    EXPECT_EQ(run({"add", "throw"}), 1);
    EXPECT_NE(err.str().find("IO_ERROR: "), std::string::npos);
}

TEST_F(stackerTest, findsTheNearestManifest) {
    const fs::path app = fs::canonical(TEST_DATA "/workspace/app");
    EXPECT_EQ(projectFlag().find(app / "src"), app);
    EXPECT_EQ(projectFlag().find(app), app);
}

TEST_F(stackerTest, aNamedProjectWinsAndNeverWalksUp) {
    const fs::path workspace = fs::canonical(TEST_DATA "/workspace");
    auto find = [](const fs::path& from, const std::string& project) {
        projectFlag it;
        it.setDir(project);
        return it.find(from);
    };
    EXPECT_EQ(find(workspace / "app", ".."), workspace);
    EXPECT_EQ(find(workspace, "app"), workspace / "app");
    for(const nchar* bad: {"src", "missing", "src/main.byeol"})
        EXPECT_TRUE(find(workspace / "app", bad).empty()) << bad;
}
