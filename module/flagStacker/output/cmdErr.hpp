/** @file */
#pragma once

#include "flagStacker/common.hpp"

namespace by {

    /**
     * @ingroup flagStacker
     * @brief one reason a program failed
     * @details every error is defined once, with its message, in @ref cmdErrCode. where one occurs, name
     * it and fill the message in:
     * @code
     *  s.getErrs().add(cmdErrCode::UNEXPECTED_ARG.with("--a"));
     * @endcode
     */
    class _nout cmdErr {
        BY(ME(cmdErr))

    public:
        cmdErr(const std::string& code, const std::string& msg);

    public:
        /** @return a name a program can check, such as `UNEXPECTED_ARG`. */
        const std::string& getCode() const;
        const std::string& getMsg() const;

        /** @return a copy whose message has each `%s` replaced with a value, in order. */
        template <typename... Ts> me with(const Ts&... vals) const { return _fill(strings{std::string(vals)...}); }

    private:
        me _fill(const strings& vals) const;

    private:
        std::string _code;
        std::string _msg;
    };
} // namespace by
