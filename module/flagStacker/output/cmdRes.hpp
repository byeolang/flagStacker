/** @file */
#pragma once

#include "flagStacker/output/cmdErr.hpp"

namespace by {

    /** errors in the order they occurred. */
    typedef std::vector<cmdErr> cmdErrs;

    /**
     * @ingroup flagStacker
     * @brief how a program ended, whatever the output format is
     */
    class _nout cmdRes {
        BY(ME(cmdRes))

    public:
        enum status {
            OK = 0,
            FAILED = 1,
            INVALID_ARGUMENT = 2,
            /** not an exit code: exit() may hold any code another process gave. */
            NOT_MATCH = -1
        };

    public:
        static me success(const std::string& msg = "");
        static me failure(const cmdErr& err);
        /** @brief for a flag the arguments aren't for, and a command line without a command. */
        static me notMatch();
        static me invalidArgument(const cmdErr& err);
        static me invalidArgument(const cmdErrs& errs);
        /** @brief for what already told its user everything, such as another process. */
        static me exit(nint status);

    public:
        /** @return false once there is an error. */
        nbool isOk() const;
        nbool isMatch() const;
        /** @return the exit code for the process. an error makes OK FAILED. */
        nint getStatus() const;
        /** @return what a success tells. a failure tells it in @ref getErrs. */
        const std::string& getMsg() const;

        cmdErrs& getErrs();
        const cmdErrs& getErrs() const BY_CONST_FUNC(getErrs());

        /** adds a typed field that only a format for programs shows. */
        me& addDetail(const stela& it);
        me& addDetail(const stela* it) BY_SIDE_FUNC(it, addDetail(*it), *this);
        const std::vector<tstr<stela>>& getDetails() const;

    private:
        cmdRes(nint state, const std::string& msg = "");

    private:
        nint _status;
        std::string _msg;
        cmdErrs _errs;
        std::vector<tstr<stela>> _details;
    };
} // namespace by
