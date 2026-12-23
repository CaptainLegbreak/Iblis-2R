// RapidJSON GenericReader::ParseArray (reader.h) for a string stream and a document handler.
// RapidJSON is published under the MIT licence; the document's own value layout is as the recorded functions have it.
#include <stddef.h>
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Header_1404CCE80
{
    unsigned int nCount;            // 0x00
    unsigned int nCapacity;         // 0x04
    union
    {
        unsigned long long nPacked; // 0x08  low 48 bits: data
        struct
        {
            unsigned short aLow[3];
            unsigned short nType;   // 0x0E
        };
    };
};
struct Stack_1404CD0E0;
void sub_00000001404CD4F0(Stack_1404CD0E0* pStack);   // 0x00000001404CD4F0
struct Stack_1404CCE80
{
    char _unk0x00[0x10];
    void* pAllocator;               // 0x10
    char _unk0x18[0x08];
    struct Values
    {
        char _unk0x00[0x18];
        unsigned char* pTop;        // 0x38
        unsigned char* pEnd;        // 0x40

        __forceinline Header_1404CCE80* Push()
        {
            if (pEnd - pTop < (long long)sizeof(Header_1404CCE80))
                sub_00000001404CD4F0(reinterpret_cast<Stack_1404CD0E0*>(this));
            Header_1404CCE80* pValue = (Header_1404CCE80*)pTop;
            pTop += sizeof(Header_1404CCE80);
            return pValue;
        }
    } tStack;                       // 0x20

    // The document's handler functions.
    __forceinline bool New(unsigned short nType)
    {
        Header_1404CCE80* pValue = tStack.Push();
        memset(pValue, 0, sizeof(Header_1404CCE80));
        if (nType)
            pValue->nType = nType;
        return true;
    }
    __forceinline bool Null() { return New(0); }
    __forceinline bool Bool(bool b) { return New(b ? 0x0A : 9); }
    __forceinline bool StartObject() { return New(3); }
    __forceinline bool StartArray() { return New(4); }
    template <int nKind, int nSize> __forceinline bool EndEmpty()
    {
        const unsigned int nCount = 0;
        unsigned char* pTop = tStack.pTop - (unsigned long long)nCount * nSize;
        tStack.pTop = pTop;
        Header_1404CCE80* pHeader = (Header_1404CCE80*)pTop - 1;
        pHeader->nType = nKind;
        pHeader->nPacked &= 0xFFFF000000000000;
        pHeader->nCapacity = nCount;
        pHeader->nCount = nCount;
        return true;
    }
};
struct Stack_1404CCDF0;
bool sub_00000001404CCDF0(Stack_1404CCDF0* pStack, unsigned int nCount);   // 0x00000001404CCDF0

namespace rapidjson {

typedef unsigned SizeType;

struct StringStream {
    typedef char Ch;

    Ch Peek() const { return *src_; }
    Ch Take() { return *src_++; }
    size_t Tell() const { return static_cast<size_t>(src_ - head_); }

    const Ch* src_;
    const Ch* head_;
};

namespace internal {
template<typename Stream>
class StreamLocalCopy {
public:
    StreamLocalCopy(Stream& original) : s(original), original_(original) {}
    ~StreamLocalCopy() { original_ = s; }

    Stream s;

private:
    Stream& original_;
};
}

template<typename InputStream>
__forceinline void SkipWhitespace(InputStream& is) {
    internal::StreamLocalCopy<InputStream> copy(is);
    InputStream& s(copy.s);

    typename InputStream::Ch c;
    while ((c = s.Peek()) == ' ' || c == '\n' || c == '\r' || c == '\t')
        s.Take();
}

enum ParseErrorCode {
    kParseErrorNone = 0,
    kParseErrorValueInvalid = 3,
    kParseErrorObjectMissName = 4,
    kParseErrorObjectMissColon = 5,
    kParseErrorObjectMissCommaOrCurlyBracket = 6,
    kParseErrorArrayMissCommaOrSquareBracket = 7,
    kParseErrorTermination = 16
};

struct ParseResult {
    bool IsError() const { return code_ != kParseErrorNone; }
    void Set(ParseErrorCode code, size_t offset = 0) { code_ = code; offset_ = offset; }

    ParseErrorCode code_;
    size_t offset_;
};

#define RAPIDJSON_PARSE_ERROR_NORETURN(parseErrorCode, offset) SetParseError(parseErrorCode, offset)
#define RAPIDJSON_PARSE_ERROR(parseErrorCode, offset) do { RAPIDJSON_PARSE_ERROR_NORETURN(parseErrorCode, offset); return; } while (0)
#define RAPIDJSON_PARSE_ERROR_EARLY_RETURN_VOID if (HasParseError()) { return; }

typedef Stack_1404CCE80 Handler;

class GenericReader {
public:
    bool HasParseError() const { return parseResult_.IsError(); }
    void SetParseError(ParseErrorCode code, size_t offset) { parseResult_.Set(code, offset); }
    void SkipWhitespaceAndComments(StringStream& is) { SkipWhitespace(is); }

    __forceinline static bool Consume(StringStream& is, char expect) {
        if (is.Peek() == expect) {
            is.Take();
            return true;
        }
        else
            return false;
    }

    void ParseArray(StringStream& is, Handler& handler);
    void ParseValue(StringStream& is, Handler& handler);   // 0x00000001407C7830

    char stack_[0x30];
    ParseResult parseResult_;
};

} // namespace rapidjson

// 0x00000001407C8000
void rapidjson::GenericReader::ParseArray(StringStream& is, Handler& handler)
{
    is.Take();  // Skip '['

    if (!handler.StartArray())
        RAPIDJSON_PARSE_ERROR(kParseErrorTermination, is.Tell());

    SkipWhitespaceAndComments(is);
    RAPIDJSON_PARSE_ERROR_EARLY_RETURN_VOID;

    if (Consume(is, ']')) {
        if (!handler.EndEmpty<4, 16>())  // empty array
            RAPIDJSON_PARSE_ERROR(kParseErrorTermination, is.Tell());
        return;
    }

    for (SizeType elementCount = 0;;) {
        ParseValue(is, handler);
        RAPIDJSON_PARSE_ERROR_EARLY_RETURN_VOID;

        ++elementCount;
        SkipWhitespaceAndComments(is);
        RAPIDJSON_PARSE_ERROR_EARLY_RETURN_VOID;

        if (Consume(is, ',')) {
            SkipWhitespaceAndComments(is);
            RAPIDJSON_PARSE_ERROR_EARLY_RETURN_VOID;
        }
        else if (Consume(is, ']')) {
            if (!sub_00000001404CCDF0(reinterpret_cast<Stack_1404CCDF0*>(&handler), elementCount))
                RAPIDJSON_PARSE_ERROR(kParseErrorTermination, is.Tell());
            return;
        }
        else
            RAPIDJSON_PARSE_ERROR(kParseErrorArrayMissCommaOrSquareBracket, is.Tell());
    }
}
