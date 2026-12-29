/** @file */
#pragma once

#include "flagStacker/flag/flag.hpp"
#include "flagStacker/output/reporter.hpp"

#include <iostream>
#include <memory>

namespace by {

    /**
     * @ingroup flagStacker
     * @brief takes the command line of a program and reports the result
     * @details derive from it and list a @ref flag for each option and a @ref cmd for each command.
     *          help, version and format come from this class, unless _initFlags() leaves super out.
     * @code
     *  podStacker::podStacker(): super("neb", NEB_VERSION) {}
     *
     *  void podStacker::_initFlags(flags& tray) const {
     *      tray.push_back(new listFlag());
     *      super::_initFlags(tray);
     *  }
     *
     *  flagArgs args(argv + 1, argv + argc);
     *  return podStacker().take(args).getStatus();
     * @endcode
     *
     * the command line is split into the command and its options first. then the options it has a use for
     * are taken, and the command after all of them. a bad argument doesn't stop this, so every one is
     * reported, and in the format of `--format` wherever it stands. the command isn't taken once there
     * was an error.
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
         * @brief takes a, then writes the result in the format the user picked
         * @param a only the command and its arguments are left in it.
         * @return cmdRes::notMatch() when no command was given though every argument was fine. nothing
         *         is written then: what to do is up to the program.
         */
        cmdRes take(flagArgs& a, std::ostream& out = std::cout, std::ostream& err = std::cerr);
        nbool canTake(const std::string& pattern) const override;
        nbool isCmd() const override;

        const flags& getFlags() const;
        const std::string& getName() const;
        const std::string& getVer() const;
        const std::string& getTitle() const;

    public:
        // for flags to call:
        /** @return false, with an error added, when there is no such format. */
        nbool setReporter(const std::string& format);

        /** @brief errors in the arguments so far. with any, the command isn't taken. */
        cmdErrs& getErrs();
        const cmdErrs& getErrs() const BY_CONST_FUNC(getErrs());
        const cmdErr& reportErr(const cmdErr& it);

    protected:
        virtual void _initFlags(flags& tray) const;

    private:
        /** @brief an option found in a command line, which waits for the command to be known. */
        struct option {
            flag* it;
            /** the name it was called by, then its arguments. */
            flagArgs args;
        };

    private:
        cmdRes take(flagArgs& a, stacker& s) override;
        /**
         * @brief moves every option from a to options, which leaves the command and its arguments.
         * @return the command, or null.
         */
        flag* _parse(flagArgs& a, std::vector<option>& options);
        /** @param cmd null when there is none. an option it has no use for is reported, not taken. */
        void _takeOptions(std::vector<option>& options, const flag* cmd);
        cmdRes _takeCmd(flag& cmd, flagArgs& a);
        /** @brief splits `-vh` at a[at] into `-v -h`, if it is what takes `-v`. */
        void _splitCluster(const flag& it, flagArgs& a, size_t at) const;
        /** @return what takes arg, or null. */
        flag* _findFlag(const std::string& arg) const;

    private:
        std::string _name;
        std::string _ver;
        std::string _title;
        mutable flags _flags;
        std::unique_ptr<reporter> _reporter;
        cmdErrs _errs;
    };
} // namespace by
