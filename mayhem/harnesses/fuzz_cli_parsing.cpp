// libFuzzer harness for HidHideCLI's command-line / script tokenizer.
// CommandInterpreter::Start feeds HidHide::CliParsing::ExtractCommands with the
// joined argv and with every line read from a script on stdin; this harness
// feeds it the fuzzer input the same way.
//
// HidHide is a Windows program, where wchar_t is a 16-bit UTF-16 code unit.
// On Linux wchar_t is 32-bit, so the input is read as little-endian UTF-16
// code units (a trailing odd byte is ignored) to keep Windows' value range.
#include "CliParsing.h"

#include <cstddef>
#include <cstdint>
#include <string>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    std::wstring line;
    line.reserve(size / 2);
    for (size_t i = 0; i + 1 < size; i += 2)
        line.push_back(static_cast<wchar_t>(data[i] | (data[i + 1] << 8)));

    auto const commands{ HidHide::CliParsing::ExtractCommands(line) };
    (void)commands;
    return 0;
}
