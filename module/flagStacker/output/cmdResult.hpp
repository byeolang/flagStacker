/** @file */
#pragma once

#include "flagStacker/common.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief how a program ended, whatever the output format is
     */
    class _nout cmdResult {
        BY(ME(cmdResult))

    public:
        enum status {
            OK = 0,
            FAILED = 1,
            INVALID_ARGUMENT = 2
        };

    public:
        static me success(const std::string& message = "");
        /** @param code a name a program can check, such as `NO_PROJECT`. */
        static me failure(const std::string& code, const std::string& message);
        static me invalidArgument(const std::string& message);
        /** @brief for what already told its user everything, such as another process. */
        static me exit(nint status);

    public:
        nbool isOk() const;
        /** @return the exit code for the process. */
        nint getStatus() const;
        const std::string& getCode() const;
        const std::string& getMessage() const;

        /** adds a typed field that only a format for programs shows. */
        me& addDetail(const stela& it);
        me& addDetail(const stela* it) BY_SIDE_FUNC(it, addDetail(*it), *this);
        const std::vector<tstr<stela>>& getDetails() const;

    private:
        cmdResult(nint state, const std::string& code, const std::string& message);

    private:
        nint _status;
        std::string _code;
        std::string _message;
        std::vector<tstr<stela>> _details;
    };
} // namespace by
