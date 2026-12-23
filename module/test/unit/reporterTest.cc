#include <flagStacker.hpp>
#include <gtest/gtest.h>
#include <sstream>

using namespace by;

namespace {
    struct reporterTest: public testing::Test {
        std::ostringstream out;
        std::ostringstream err;
    };
}

TEST_F(reporterTest, resultCarriesStatusCodeAndMessage) {
    EXPECT_EQ(cmdResult::success().getStatus(), 0);
    EXPECT_EQ(cmdResult::failure("NO_POD", "not found").getStatus(), 1);
    EXPECT_EQ(cmdResult::invalidArgument("missing name").getStatus(), 2);
    EXPECT_EQ(cmdResult::failure("NO_POD", "not found").getCode(), "NO_POD");
    EXPECT_FALSE(cmdResult::failure("", "").getCode().empty());
}

TEST_F(reporterTest, textSplitsOutputAndDiagnostics) {
    textReporter().write(cmdResult::success("installed\n"), out, err);
    textReporter().write(cmdResult::success(), out, err);
    textReporter().write(cmdResult::failure("MISSING", "no file"), out, err);
    EXPECT_EQ(out.str(), "installed\n");
    EXPECT_EQ(err.str(), "MISSING: no file\n");
}

TEST_F(reporterTest, textLeavesDetailsOut) {
    textReporter().write(cmdResult::success("ok").addDetail(new boolStela(true, "changed")), out, err);
    EXPECT_EQ(out.str(), "ok\n");
}

TEST_F(reporterTest, stelaWritesTypedDetails) {
    auto* version = new verStela(1, 2, 3);
    version->setName("version");
    stelaReporter().write(cmdResult::success().addDetail(version), out, err);
    auto doc = stelaParser().parse(out.str());
    ASSERT_TRUE(doc);
    EXPECT_EQ(doc->sub("schemaVer").asInt(), 1);
    EXPECT_TRUE(doc->sub("success").asBool());
    EXPECT_TRUE(dynamic_cast<verStela*>(&doc->sub("version")));
    EXPECT_FALSE(doc->sub("error").isExist());
    EXPECT_TRUE(err.str().empty());
}

TEST_F(reporterTest, stelaNamesAFailureWithoutACode) {
    stelaReporter().write(cmdResult::exit(7), out, err);
    auto doc = stelaParser().parse(out.str());
    ASSERT_TRUE(doc);
    EXPECT_FALSE(doc->sub("success").asBool());
    EXPECT_EQ(doc->sub("error").sub("code").asStr(), "FAILED");
}

TEST_F(reporterTest, stelaEscapesUntrustedStrings) {
    const std::string message = "한글 \"12\\34\nsuccess := true\t$99";
    stelaReporter().write(cmdResult::invalidArgument(message), out, err);
    auto doc = stelaParser().parse(out.str());
    ASSERT_TRUE(doc);
    EXPECT_FALSE(doc->sub("success").asBool());
    EXPECT_EQ(doc->sub("error").sub("code").asStr(), "INVALID_ARGUMENT");
    EXPECT_EQ(doc->sub("error").sub("message").asStr(), message);
}
