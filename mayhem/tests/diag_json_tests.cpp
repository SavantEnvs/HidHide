// Known-answer tests for hidhide::diag (Watchdog/HidHideDiagnosticsJson.cpp).
// Upstream has no tests for this file; these pin its documented behaviour.
#include <gtest/gtest.h>

#include "HidHideDiagnosticsJson.hpp"

#include <Poco/Exception.h>
#include <Poco/JSON/Object.h>

#include <sstream>

using namespace hidhide::diag;

TEST(DiagJson, EmptyBodyGivesDefaults)
{
    const auto r = ParseStartBody("");
    EXPECT_EQ(TraceScope::Full, r.scope);
    EXPECT_TRUE(r.tuneChannels);
}

TEST(DiagJson, ScopeAndTuneChannels)
{
    const auto r = ParseStartBody(R"({"scope":"driver","tuneChannels":false})");
    EXPECT_EQ(TraceScope::Driver, r.scope);
    EXPECT_FALSE(r.tuneChannels);
}

TEST(DiagJson, ScopeIsCaseInsensitive)
{
    EXPECT_EQ(TraceScope::Userspace, ParseStartBody(R"({"scope":"UserSpace"})").scope);
    EXPECT_EQ(TraceScope::Full, ParseStartBody(R"({"scope":"FULL","tuneChannels":true})").scope);
}

TEST(DiagJson, UnknownScopeKeepsDefault)
{
    const auto r = ParseStartBody(R"({"scope":"kernel"})");
    EXPECT_EQ(TraceScope::Full, r.scope);
}

TEST(DiagJson, MalformedJsonThrows)
{
    EXPECT_THROW(ParseStartBody("{\"scope\":"), Poco::Exception);
}

TEST(DiagJson, ParseScopeValues)
{
    EXPECT_EQ(TraceScope::Driver, *ParseScope("Driver"));
    EXPECT_FALSE(ParseScope("drive").has_value());
}

TEST(DiagJson, WriteErrorJson)
{
    Poco::JSON::Object out;
    WriteErrorJson(out, ApiError{ "busy", "already recording", 5ul });
    std::ostringstream os;
    out.stringify(os);
    EXPECT_NE(std::string::npos, os.str().find("\"code\":\"busy\""));
    EXPECT_NE(std::string::npos, os.str().find("\"win32\":5"));
}
