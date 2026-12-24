/** @file */
#pragma once

#include "flagStacker/flag/command.hpp"
#include "flagStacker/output/reporter.hpp"

#include <iostream>
#include <memory>

namespace by {

    /**
     * @ingroup flagStacker
     * @brief reads the command line of a program, runs its command and reports the result
     * @details derive from it and list a @ref flag for each option and a @ref command for each
     *          command. help, version and format come from this class, unless _initFlags()
     *          leaves super out.
     * @code
     *  podStacker::podStacker(): super("neb", NEB_VERSION) {}
     *
     *  void podStacker::_initFlags(flags& tray) const {
     *      tray.push_back(new listFlag());
     *      super::_initFlags(tray);
     *  }
     *
     *  return podStacker().run(flagArgs(argv + 1, argv + argc));
     * @endcode
     *
     * a bad argument doesn't stop the reading, so every one is reported, and in the format of
     * `--format` wherever it stands. nothing but a prior command, such as `--help`, runs once
     * there was an error.
     * an instance is good for one command line.
     */
    class _nout stacker: public flagable {
        BY(ME(stacker, flagable))

    public:
        /** @param title one line for the help, such as `nebularPods - package manager for Byeol`. */
        stacker(const std::string& name = "", const std::string& ver = "", const std::string& title = "");
        stacker(const me&) = delete;
        virtual ~stacker();

    public:
        me& operator=(const me&) = delete;

    public:
        /**
         * @brief @ref work, then writes the result in the format the user picked
         * @return the exit code for the process.
         */
        nint run(const flagArgs& a, std::ostream& out = std::cout, std::ostream& err = std::cerr);
        /** @brief reads a and runs its command, for a program that reports in its own way. */
        cmdRes work(const flagArgs& a);

        using flagable::take;
        /** @brief only reads: it leaves in a what no flag took, and runs no command. */
        res take(flagArgs& a);
        nbool canTake(const std::string& pattern) const override;

        const flags& getFlags() const;
        const std::string& getName() const;
        const std::string& getVer() const;
        const std::string& getTitle() const;

    public:
        // for flags to call. these give false, with an error added, when they refuse.
        /**
         * @brief keeps cmd to run it once every argument is read, since its options may come after it.
         * @details a second command is refused, but a prior one takes the place of any other. among
         * prior ones the first stays.
         */
        nbool setCommand(command& cmd, const flagArgs& tray);
        nbool setReporter(const std::string& format);

        /** @brief errors in the arguments so far. with any, no command but a prior one runs. */
        cmdErrs& getErrs();
        const cmdErrs& getErrs() const BY_CONST_FUNC(getErrs());

    protected:
        virtual void _initFlags(flags& tray) const;
        /** @brief what to do when no command was given, which is an error unless overridden. */
        virtual cmdRes _onNoCommand();

    private:
        res take(flagArgs& a, stacker& s) override;
        nbool _checkFlags();

    private:
        struct taken {
            const flag* by;
            std::string name;
        };

        std::string _name;
        std::string _ver;
        std::string _title;
        mutable flags _flags;
        std::vector<taken> _takens;
        command* _command = nullptr;
        flagArgs _tray;
        std::unique_ptr<reporter> _reporter;
        cmdErrs _errs;
    };
} // namespace by
