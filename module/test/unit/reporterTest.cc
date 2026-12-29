#include <flagStacker.hpp>
#include <gtest/gtest.h>
#include <sstream>

using namespace by;

namespace {
    struct reporterTest: public testing::Test {
        std::ostringstream out;
        std::ostringstream err;
    };

    BY_CMD_ERR(NO_POD, "not found")
}

TEST_F(reporterTest, resultCarriesStatusAndErrors) {
    EXPECT_EQ(cmdRes::success().getStatus(), 0);
    EXPECT_EQ(cmdRes::failure(NO_POD).getStatus(), 1);
    EXPECT_EQ(cmdRes::invalidArgument(NO_POD).getStatus(), 2);
    EXPECT_EQ(cmdRes::failure(NO_POD).getErrs()[0].getCode(), "NO_POD");
}

TEST_F(reporterTest, fillsTheMessageInOrder) {
    const cmdErr mismatch("MISMATCH", "expected %s, found %s");
    EXPECT_EQ(mismatch.with("%s", std::string("b")).getMsg(), "expected %s, found b");
    EXPECT_EQ(mismatch.with("a", "b", "c").getMsg(), "expected a, found b");
    EXPECT_EQ(mismatch.with("a").getMsg(), "expected a, found %s");
    EXPECT_EQ(mismatch.getMsg(), "expected %s, found %s");
    EXPECT_EQ(mismatch.with("a", "b").getCode(), "MISMATCH");
}

TEST_F(reporterTest, anErrorMakesASuccessFail) {
    cmdRes res = cmdRes::success("half done");
    res.getErrs().push_back(NO_POD);
    EXPECT_FALSE(res.isOk());
    EXPECT_EQ(res.getStatus(), 1);

    textReporter().write(res, out, err);
    EXPECT_EQ(out.str(), "half done\n");
    EXPECT_EQ(err.str(), "NO_POD: not found\n");
}

TEST_F(reporterTest, textSplitsOutputAndDiagnostics) {
    textReporter().write(cmdRes::success("installed\n"), out, err);
    textReporter().write(cmdRes::success(), out, err);
    textReporter().write(cmdRes::failure(NO_POD), out, err);
    EXPECT_EQ(out.str(), "installed\n");
    EXPECT_EQ(err.str(), "NO_POD: not found\n");
}

TEST_F(reporterTest, textLeavesDetailsOut) {
    textReporter().write(cmdRes::success("ok").addDetail(new boolStela(true, "changed")), out, err);
    EXPECT_EQ(out.str(), "ok\n");
}

TEST_F(reporterTest, stelaWritesTypedDetails) {
    auto* version = new verStela(1, 2, 3);
    version->setName("version");
    stelaReporter().write(cmdRes::success().addDetail(version), out, err);
    auto doc = stelaParser().parse(out.str());
    ASSERT_TRUE(doc);
    EXPECT_EQ(doc->sub("schemaVer").asInt(), 1);
    EXPECT_TRUE(doc->sub("success").asBool());
    EXPECT_TRUE(dynamic_cast<verStela*>(&doc->sub("version")));
    EXPECT_FALSE(doc->sub("errors").isExist());
    EXPECT_TRUE(err.str().empty());
}

TEST_F(reporterTest, stelaNamesAFailureWithoutACode) {
    stelaReporter().write(cmdRes::exit(7), out, err);
    auto doc = stelaParser().parse(out.str());
    ASSERT_TRUE(doc);
    EXPECT_FALSE(doc->sub("success").asBool());
    ASSERT_EQ(doc->sub("errors").len(), 1);
    EXPECT_EQ(doc->sub("errors").sub(0).sub("code").asStr(), "EXITED");
    EXPECT_EQ(doc->sub("errors").sub(0).sub("message").asStr(), "ended with status 7");
}

TEST_F(reporterTest, stelaEscapesUntrustedStrings) {
    const std::string message = "한글 \"12\\34\nsuccess := true\t$99";
    cmdRes res = cmdRes::invalidArgument(cmdErrCode::UNEXPECTED_ARG.with(message));
    res.getErrs().push_back(cmdErr("NEXT", message));
    stelaReporter().write(res, out, err);
    auto doc = stelaParser().parse(out.str());
    ASSERT_TRUE(doc);
    EXPECT_FALSE(doc->sub("success").asBool());
    stela& errs = doc->sub("errors");
    ASSERT_EQ(errs.len(), 2);
    EXPECT_EQ(errs.sub(0).sub("code").asStr(), "UNEXPECTED_ARG");
    EXPECT_EQ(errs.sub(0).sub("message").asStr(), "unexpected argument: " + message);
    EXPECT_EQ(errs.sub(1).sub("code").asStr(), "NEXT");
    EXPECT_EQ(errs.sub(1).sub("message").asStr(), message);
}
