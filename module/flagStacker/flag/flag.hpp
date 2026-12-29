/// @file
#pragma once

#include "flagStacker/flag/flagable.hpp"
#include "flagStacker/flag/flagArgs.hpp"

namespace by {

    class stacker;

    /** @ingroup frontend
     *  @brief Base class for command-line flag handling
     *  @details Handles flags commonly seen in shell-based programs. Note this class doesn't
     *  represent a flag like `--version`, but rather handles whether such flags exist and
     *  what actions to take.
     *
     *  @section flag_descriptions Flag descriptions
     *  Each flag defines not only its name but also a description of its functionality.
     *  These are used by @ref helpFlag.
     *
     *  @section regex_pattern_matching Regex pattern matching
     *  Each flag class has a defined pattern to search for. For example, @ref verFlag
     *  searches for the `--version` string in program arguments. If found, it retrieves
     *  version info from @ref buildFeature and outputs it. This behavior works by calling
     *  `flag::take()`, which uses the regex defined in each derived class's `_getRegExpr()`
     *  to find the desired pattern. Since regex is used, flag order is ignored.
     *
     *  Multiple patterns can be defined in regex:
     *  @code
     *      const strings& me::_getRegExpr() const {
     *          static strings inner{"^\\-S$", "^\\--show-structure$"};
     *          return inner;
     *      }
     *  @endcode
     *  Matches either `^\-S$` or `^\--show-structure$`.
     *
     *  @section consuming_multiple_flag_arguments Consuming multiple flag arguments
     *  Consider verFlag: when `--version` exists in arguments, it outputs version.
     *  @ref stacker takes `--version` alone out of @ref flagArgs and hands it to verFlag.
     *
     *  Now consider @ref bufferSrcFlag, used like:
     *  `--script "main() void: print(\"wow!\")"`
     *
     *  Breaking this down: `--script` indicates flag start, followed by space and
     *  `"<your code>"` which is the frontend code body argument to execute. Some flags consume
     *  not just the matched pattern but additional arguments. Each derived flag class can
     *  override `getArgCount()` to specify how many additional arguments to extract.
     *
     *  @section commands Commands
     *  A flag does all it has to in `_onTake()`. An option, such as bufferSrcFlag, keeps what was
     *  given there. What has to come after every option, such as `install` or `--version`, is a
     *  @ref cmd: @ref stacker takes it last, wherever it stands.
     */
    class _nout flag: public flagable {
    public:
        /** @brief for getArgCount(), to take everything left, options of the program included. */
        static constexpr ncnt ALL_ARGS = -1;

    public:
        virtual ~flag() = default;

    public:
        virtual const nchar* getName() const = 0;
        virtual const nchar* getDescription() const = 0;

        /** @param a the name it was called by, then its arguments, and nothing else. */
        cmdRes take(flagArgs& a, stacker& s) override;

        /**
         *  @param pattern it's used to determine whether a pattern for a flag or not.
         *                 it usually starts with one or two hyphens.
         *  @details a short option to cluster needs a pattern without `$`, such as `^-v` for `-vh`. one
         *           with arguments needs `$`, or `-shere` would be taken as `-s`.
         */
        nbool canTake(const std::string& pattern) const override;

        nbool isCmd() const override;

        /**
         *  when this flag matched to one of args, the value of returning this func will be
         *  count of continuous argument of this flag. an option of the program doesn't count as
         *  one, but any other value may start with a hyphen.
         */
        virtual ncnt getArgCount() const;

        /** @return how many arguments follow this flag at a[at]. it's 0 when one is missing. */
        ncnt countArgs(const flagArgs& a, size_t at, const stacker& s) const;

        /**
         *  @param cmd the command given along with this flag.
         *  @return false when cmd has no use for this flag, which makes the call an error.
         */
        virtual nbool isFor(const flag& cmd) const;

    protected:
        /**
         * @param tray the name it was called by, then its arguments.
         * @param s what took this flag. report a bad argument with its reportErr().
         * @return what a cmd ended with. it's ignored for an option, which only sets something: the
         *         work is for a cmd.
         */
        virtual cmdRes _onTake(const flagArgs& tray, stacker& s) = 0;

        virtual const strings& _getRegExpr() const = 0;
    };

    typedef std::vector<flag*> flags;
} // namespace by
