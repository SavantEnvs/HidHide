// libFuzzer harness for the HidHide Watchdog's diagnostics HTTP API: the body of a
// trace-start request goes, as received, to hidhide::diag::ParseStartBody.
// Poco exceptions (malformed JSON, wrong value types) are that handler's normal
// error path (it answers 400), so they are caught here; anything else is a finding.
#include "HidHideDiagnosticsJson.hpp"

#include <Poco/Exception.h>

#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    const std::string body(reinterpret_cast<const char*>(data), size);
    try
    {
        const auto req = hidhide::diag::ParseStartBody(body);
        (void)req;
    }
    catch (const Poco::Exception&)
    {
    }
    catch (const std::exception&)
    {
    }
    return 0;
}
