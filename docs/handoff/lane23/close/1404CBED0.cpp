// RapidJSON GenericReader::ParseString and ParseStringToStream (reader.h) for a bounded memory stream and a document
// handler. RapidJSON is published under the MIT licence.
#include <stddef.h>

struct Stack_1404CD0E0;
struct Writer_1404CCF10;
struct Cursor_1404C5F20 { const unsigned char* pCur; void* p8; const unsigned char* pEnd; };

// The callee's recorded body, so that the compiler knows which registers it leaves alone.
// 0x00000001404C5F20
static __declspec(noinline) unsigned char sub_00000001404C5F20(Cursor_1404C5F20** ppCursor)
{
    Cursor_1404C5F20* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
}

bool sub_00000001404CCF10(Writer_1404CCF10* pThis, const char* pText, unsigned int nLength);   // 0x00000001404CCF10

namespace rapidjson {

typedef unsigned SizeType;
class CrtAllocator;

// iblis: differs LTCG dropped the count argument of Expand in this build of the reader
namespace internal {

template <typename Allocator>
class Stack {
public:
    template<typename T>
    void Reserve(size_t count = 1) {
        if (static_cast<ptrdiff_t>(sizeof(T) * count) > (stackEnd_ - stackTop_))
            Expand<T>();
    }

    template<typename T>
    T* Push(size_t count = 1) {
        Reserve<T>(count);
        return PushUnsafe<T>(count);
    }

    template<typename T>
    T* PushUnsafe(size_t count = 1) {
        T* ret = reinterpret_cast<T*>(stackTop_);
        stackTop_ += sizeof(T) * count;
        return ret;
    }

    template<typename T>
    T* Pop(size_t count) {
        stackTop_ -= count * sizeof(T);
        return reinterpret_cast<T*>(stackTop_);
    }

    template<typename T>
    void Expand();

    Allocator* allocator_;
    Allocator* ownAllocator_;
    char* stack_;
    char* stackTop_;
    char* stackEnd_;
    size_t initialCapacity_;
};

template <> template <> void Stack<CrtAllocator>::Expand<char>();   // 0x00000001404CD3B0

} // namespace internal

struct MemoryStream {
    typedef char Ch;

    __forceinline Ch Peek() const { return src_ == end_ ? '\0' : *src_; }
    __forceinline Ch Take() { return src_ == end_ ? '\0' : *src_++; }
    __forceinline size_t Tell() const { return static_cast<size_t>(src_ - begin_); }

    const Ch* src_;
    const Ch* begin_;
    const Ch* end_;
    size_t size_;
};

class EncodedInputStream {
public:
    typedef char Ch;

    __forceinline Ch Peek() const { return static_cast<Ch>(sub_00000001404C5F20((Cursor_1404C5F20**)this)); }
    __forceinline Ch PeekInline() const { return is_.Peek(); }
    __forceinline Ch Take() { const Ch c = is_.Take(); return c; }
    __forceinline size_t Tell() const { return is_.Tell(); }

    MemoryStream& is_;
};

template<typename CharType>
class StackStream {
public:
    typedef CharType Ch;

    StackStream(internal::Stack<CrtAllocator>& stack) : stack_(stack), length_(0) {}
    __forceinline void Put(Ch c) {
        Ch* p = stack_.template Push<Ch>();
        *p = c;
        ++length_;
    }
    __forceinline size_t Length() const { return length_; }
    __forceinline Ch* Pop() { return stack_.template Pop<Ch>(length_); }

    internal::Stack<CrtAllocator>& stack_;
    SizeType length_;
};

template<typename CharType = char>
struct UTF8 {
    typedef CharType Ch;

    template<typename OutputStream>
    __declspec(noinline) static void Encode(OutputStream& os, unsigned codepoint) {
        if (codepoint <= 0x7F)
            os.Put(static_cast<Ch>(codepoint & 0xFF));
        else if (codepoint <= 0x7FF) {
            os.Put(static_cast<Ch>(0xC0 | ((codepoint >> 6) & 0xFF)));
            os.Put(static_cast<Ch>(0x80 | ((codepoint & 0x3F))));
        }
        else if (codepoint <= 0xFFFF) {
            os.Put(static_cast<Ch>(0xE0 | ((codepoint >> 12) & 0xFF)));
            os.Put(static_cast<Ch>(0x80 | ((codepoint >> 6) & 0x3F)));
            os.Put(static_cast<Ch>(0x80 | (codepoint & 0x3F)));
        }
        else {
            os.Put(static_cast<Ch>(0xF0 | ((codepoint >> 18) & 0xFF)));
            os.Put(static_cast<Ch>(0x80 | ((codepoint >> 12) & 0x3F)));
            os.Put(static_cast<Ch>(0x80 | ((codepoint >> 6) & 0x3F)));
            os.Put(static_cast<Ch>(0x80 | (codepoint & 0x3F)));
        }
    }

    template <typename InputStream, typename OutputStream>
    __forceinline static bool Transcode(InputStream& is, OutputStream& os) {
        os.Put(is.Take());
        return true;
    }
};
// the recorded body, for what it does with the stream
// 0x00000001404CD240
template void UTF8<char>::Encode(StackStream<char>& os, unsigned codepoint);

enum ParseErrorCode {
    kParseErrorNone = 0,
    kParseErrorStringUnicodeEscapeInvalidHex = 8,
    kParseErrorStringUnicodeSurrogateInvalid = 9,
    kParseErrorStringEscapeInvalid = 10,
    kParseErrorStringMissQuotationMark = 11,
    kParseErrorStringInvalidEncoding = 12,
    kParseErrorTermination = 16
};

struct ParseResult {
    ParseResult() {}
    typedef bool (ParseResult::*BooleanType)() const;
    operator BooleanType() const { return IsError() ? &ParseResult::IsError : 0; }
    bool IsError() const { return code_ != kParseErrorNone; }
    void Set(ParseErrorCode code, size_t offset = 0) { code_ = code; offset_ = offset; }

    ParseErrorCode code_;
    size_t offset_;
};

#define RAPIDJSON_PARSE_ERROR_NORETURN(parseErrorCode, offset) SetParseError(parseErrorCode, offset)
#define RAPIDJSON_PARSE_ERROR(parseErrorCode, offset) do { RAPIDJSON_PARSE_ERROR_NORETURN(parseErrorCode, offset); return; } while (0)
#define RAPIDJSON_PARSE_ERROR_EARLY_RETURN(value) if (HasParseError()) { return value; }
#define RAPIDJSON_PARSE_ERROR_EARLY_RETURN_VOID if (HasParseError()) { return; }

extern "C" void* memcpy(void*, const void*, size_t);
struct Code { int n; Code(const Code& o) : n(o.n) {} Code(int x) : n(x) {} };
struct Bits { unsigned n : 8; unsigned r : 24; };
__forceinline bool IsFailed(ParseResult t) { return t.IsError(); }
struct Handler {
    __forceinline bool String(const char* str, SizeType length, bool copy) { (void)copy; return sub_00000001404CCF10((Writer_1404CCF10*)this, str, length); }
    __forceinline bool Key(const char* str, SizeType length, bool copy) { return String(str, length, copy); }
};

class GenericReader {
public:
    typedef char Ch;

    bool HasParseError() const { return parseResult_.IsError(); }
    __forceinline ParseResult GetResult() const { return parseResult_; }
    __forceinline ParseErrorCode GetCode() const { const ParseResult tResult = parseResult_; return tResult.code_; }
    void SetParseError(ParseErrorCode code, size_t offset) { parseResult_.Set(code, offset); }

    void ParseString(EncodedInputStream& is, Handler& handler, bool isKey);

    template<typename InputStream>
    __forceinline static bool Consume(InputStream& is, typename InputStream::Ch expect) {
        if (is.PeekInline() == expect) {
            is.Take();
            return true;
        }
        else
            return false;
    }

    // Helper function to parse four hexadecimal digits in \uXXXX in ParseString().
    template<typename InputStream>
    __forceinline unsigned ParseHex4Inline(InputStream& is, size_t escapeOffset) {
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
    unsigned ParseHex4(EncodedInputStream& is, size_t escapeOffset);

    internal::Stack<CrtAllocator> stack_;
    ParseResult parseResult_;
};

} // namespace rapidjson

// 0x00000001404CD1B0
__declspec(noinline) unsigned rapidjson::GenericReader::ParseHex4(EncodedInputStream& is, size_t escapeOffset)
{
    return ParseHex4Inline(is, escapeOffset);
}

// 0x00000001404CBED0
void rapidjson::GenericReader::ParseString(EncodedInputStream& is, Handler& handler, bool isKey)
{
    EncodedInputStream& s(is);
    s.Take();  // Skip '\"'

    bool success = false;
    StackStream<char> os(stack_);
    static const char escape[256] = {   // 0x0000000141735810
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, '"', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '/',
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '\\', 0, 0, 0,
        0, 0, '\b', 0, 0, 0, '\f', 0, 0, 0, 0, 0, 0, 0, '\n', 0,
        0, 0, '\r', 0, '\t', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    };
    for (;;) {
        Ch c = s.Peek();
        if (c == '\\') {    // Escape
            size_t escapeOffset = s.Tell();    // For invalid escaping, report the initial '\\' as error offset
            s.Take();
            Ch e = s.Peek();
            Ch cEscaped = escape[static_cast<unsigned char>(e)];
            if (cEscaped) {
                s.Take();
                os.Put(static_cast<char>(cEscaped));
            }
            else if (e == 'u') {    // Unicode
                s.Take();
                unsigned codepoint = ParseHex4(s, escapeOffset);
                RAPIDJSON_PARSE_ERROR_EARLY_RETURN_VOID;
                if (codepoint >= 0xD800 && codepoint <= 0xDBFF) {
                    // Handle UTF-16 surrogate pair
                    if (!Consume(s, '\\') || !Consume(s, 'u'))
                        RAPIDJSON_PARSE_ERROR(kParseErrorStringUnicodeSurrogateInvalid, escapeOffset);
                    unsigned codepoint2 = ParseHex4Inline(s, escapeOffset);
                    RAPIDJSON_PARSE_ERROR_EARLY_RETURN_VOID;
                    if (codepoint2 < 0xDC00 || codepoint2 > 0xDFFF)
                    {
                        RAPIDJSON_PARSE_ERROR_NORETURN(kParseErrorStringUnicodeSurrogateInvalid, escapeOffset);
                        break;
                    }
                    codepoint = (((codepoint - 0xD800) << 10) | (codepoint2 - 0xDC00)) + 0x10000;
                }
                UTF8<char>::Encode(os, codepoint);
            }
            else
                RAPIDJSON_PARSE_ERROR(kParseErrorStringEscapeInvalid, escapeOffset);
        }
        else if (c == '"') {    // Closing double quote
            s.Take();
            os.Put('\0');   // null-terminate the string
            break;
        }
        else if (static_cast<unsigned char>(c) < 0x20) {
            if (c == '\0')
                RAPIDJSON_PARSE_ERROR(kParseErrorStringMissQuotationMark, s.Tell());
            else
                RAPIDJSON_PARSE_ERROR(kParseErrorStringInvalidEncoding, s.Tell());
        }
        else {
            size_t offset = s.Tell();
            if (!UTF8<char>::Transcode(s, os))
                RAPIDJSON_PARSE_ERROR(kParseErrorStringInvalidEncoding, offset);
        }
    }
    const ParseResult t = parseResult_;
    if (t.IsError())
        return;
    for (int n = t.code_; n; --n) {}
    SizeType length = static_cast<SizeType>(os.Length()) - 1;
    const char* const str = os.Pop();
    if (isKey)
    {
        if (handler.Key(str, length, true))
            return;
    }
    else if (handler.String(str, length, true))
        return;
    RAPIDJSON_PARSE_ERROR_NORETURN(kParseErrorTermination, s.Tell());
}
