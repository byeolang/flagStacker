/** @file */
#pragma once

#include "flagStacker/output/cmdErr.hpp"

/** defines a @ref by::cmdErr named A, whose code is that name and message is B. */
#define BY_CMD_ERR(A, B) inline const ::by::cmdErr A(#A, B);

/**
 * every error of flagStacker. a program adds its own in a header like this one, to the same
 * namespace, so a code has one message wherever it is used.
 */
namespace by::cmdErrCode {
#define PAIRX BY_CMD_ERR
    // not FAILED: windows.h has a macro of that name.
    PAIRX(EXITED, "ended with status %s")
    PAIRX(IO_ERROR, "%s")

    // arguments:
    PAIRX(MANY_COMMANDS, "give one command at a time: %s and %s found")
    PAIRX(UNEXPECTED_ARG, "unexpected argument: %s")
    PAIRX(MISSING_ARG, "missing argument: `%s`")
    PAIRX(UNUSED_OPTION, "`%s` doesn't take %s")
    PAIRX(UNKNOWN_FORMAT, "unknown output format: %s")
#undef PAIRX
} // namespace by::cmdErrCode
