// RapidJSON GenericReader::ParseHex4 for a stream over memory (reader.h, encodedstream.h, memorystream.h).
// RapidJSON is published under the MIT licence.
#include <stddef.h>

struct Cursor_1404C5F20 { const unsigned char* pCur; void* p8; const unsigned char* pEnd; };
// the recorded body, so the caller knows which registers it leaves alone
// 0x00000001404C5F20
static __declspec(noinline) unsigned char sub_00000001404C5F20(Cursor_1404C5F20** ppCursor)
{
    Cursor_1404C5F20* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
}

namespace rapidjson {

struct MemoryStream {
    typedef unsigned char Ch;
    Ch Take() { return src_ == end_ ? '\0' : *src_++; }

    const Ch* src_;     // 0x00
    const Ch* begin_;   // 0x08
    const Ch* end_;     // 0x10
};

struct EncodedInputStream {
    typedef char Ch;
    __forceinline Ch Peek() const { return (Ch)sub_00000001404C5F20((Cursor_1404C5F20**)this); }
    __forceinline Ch Take() { return (Ch)is_->Take(); }

    MemoryStream* is_;
};

enum ParseErrorCode {
    kParseErrorNone = 0,
    kParseErrorStringUnicodeEscapeInvalidHex = 8
};

struct ParseResult {
    bool IsError() const { return code_ != kParseErrorNone; }
    void Set(ParseErrorCode code, size_t offset = 0) { code_ = code; offset_ = offset; }

    ParseErrorCode code_;
    size_t offset_;
};

#define RAPIDJSON_PARSE_ERROR_NORETURN(parseErrorCode, offset) SetParseError(parseErrorCode, offset)
#define RAPIDJSON_PARSE_ERROR_EARLY_RETURN(value) if (HasParseError()) { return value; }

class GenericReader {
public:
    typedef char Ch;

    unsigned sub_00000001404CD1B0(EncodedInputStream& is, size_t escapeOffset);

    bool HasParseError() const { return parseResult_.IsError(); }
    void SetParseError(ParseErrorCode code, size_t offset) { parseResult_.Set(code, offset); }

    char stack_[0x30];              // 0x00
    ParseResult parseResult_;       // 0x30
};

} // namespace rapidjson

// Helper function to parse four hexadecimal digits in \uXXXX in ParseString().
// 0x00000001404CD1B0
unsigned rapidjson::GenericReader::sub_00000001404CD1B0(EncodedInputStream& is, size_t escapeOffset)
{
    unsigned codepoint = 0;
    for (int i = 0; i < 4; i++) {
        Ch c = is.Peek();
        codepoint <<= 4;
        codepoint += static_cast<unsigned>(c);
        if (c >= '0' && c <= '9')
            codepoint -= '0';
        else if (c >= 'A' && c <= 'F')
            codepoint -= 'A' - 10;
        else if (c >= 'a' && c <= 'f')
            codepoint -= 'a' - 10;
        else {
            RAPIDJSON_PARSE_ERROR_NORETURN(kParseErrorStringUnicodeEscapeInvalidHex, escapeOffset);
            RAPIDJSON_PARSE_ERROR_EARLY_RETURN(0);
        }
        is.Take();
    }
    return codepoint;
}
