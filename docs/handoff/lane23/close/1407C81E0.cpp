// RapidJSON GenericReader::ParseNumber (reader.h) for a string stream and a document handler.
// RapidJSON is published under the MIT licence; the document's own value layout is as the recorded functions have it.
#include <stddef.h>
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Document_1404CCFA0;
struct Document_1404CD030;
struct Document_1404CD0E0;
struct Document_1404CD150;
bool sub_00000001404CCFA0(Document_1404CCFA0* pDocument, long long i64);   // 0x00000001404CCFA0
bool sub_00000001404CD030(Document_1404CD030* pDocument, long long i64);   // 0x00000001404CD030
bool sub_00000001404CD0E0(Document_1404CD0E0* pDocument, unsigned int u);   // 0x00000001404CD0E0
bool sub_00000001404CD150(Document_1404CD150* pDocument, int i);   // 0x00000001404CD150
extern const double g_0000000141734E20[];   // 0x0000000141734E20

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
    __forceinline bool Double(double d)
    {
        Header_1404CCE80* pValue = tStack.Push();
        memset(pValue, 0, sizeof(Header_1404CCE80));
        *(double*)pValue = d;
        pValue->nType = 0x216;
        return true;
    }
    __forceinline bool Int(int i) { return sub_00000001404CD150((Document_1404CD150*)this, i); }
    __forceinline bool Uint(unsigned int u) { return sub_00000001404CD0E0((Document_1404CD0E0*)this, u); }
    __forceinline bool Int64(long long i64) { return sub_00000001404CD030((Document_1404CD030*)this, i64); }
    __forceinline bool Uint64(unsigned long long u64) { return sub_00000001404CCFA0((Document_1404CCFA0*)this, u64); }
};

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

namespace internal {
inline double Pow10(int n) { return g_0000000141734E20[n]; }

inline double FastPath(double significand, int exp) {
    if (exp < -308)
        return 0.0;
    else if (exp >= 0)
        return significand * internal::Pow10(exp);
    else
        return significand / internal::Pow10(-exp);
}

inline double StrtodNormalPrecision(double d, int p) {
    if (p < -308) {
        // Prevent expSum < -308, making Pow10(p) = 0
        d = FastPath(d, -308);
        d = FastPath(d, p + 308);
    }
    else
        d = FastPath(d, p);
    return d;
}
}

enum ParseErrorCode {
    kParseErrorNone = 0,
    kParseErrorValueInvalid = 3,
    kParseErrorObjectMissName = 4,
    kParseErrorObjectMissColon = 5,
    kParseErrorObjectMissCommaOrCurlyBracket = 6,
    kParseErrorArrayMissCommaOrSquareBracket = 7,
    kParseErrorNumberTooBig = 13,
    kParseErrorNumberMissFraction = 14,
    kParseErrorNumberMissExponent = 15,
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

    template<typename InputStream>
    class NumberStream {
    public:
        typedef typename InputStream::Ch Ch;

        NumberStream(GenericReader& reader, InputStream& s) : is(s) { (void)reader; }

        __forceinline Ch Peek() const { return is.Peek(); }
        __forceinline Ch TakePush() { return is.Take(); }
        __forceinline Ch Take() { return is.Take(); }

        size_t Tell() { return is.Tell(); }
        size_t Length() { return 0; }
        const char* Pop() { return 0; }

    protected:
        InputStream& is;
    };

    template<typename InputStream>
    __forceinline static bool Consume(InputStream& is, char expect) {
        if (is.Peek() == expect) {
            is.Take();
            return true;
        }
        else
            return false;
    }

    void ParseNumber(StringStream& is, Handler& handler);

    char stack_[0x30];
    ParseResult parseResult_;
};

} // namespace rapidjson

// 0x00000001407C81E0
void rapidjson::GenericReader::ParseNumber(StringStream& is, Handler& handler)
{
    typedef unsigned long long uint64_t;
    typedef long long int64_t;
    typedef int int32_t;

    internal::StreamLocalCopy<StringStream> copy(is);
    NumberStream<StringStream> s(*this, copy.s);

    size_t startOffset = s.Tell();
    double d = 0.0;
    bool useNanOrInf = false;

    // Parse minus
    bool minus = Consume(s, '-');

    // Parse int: zero / ( digit1-9 *DIGIT )
    unsigned i = 0;
    uint64_t i64 = 0;
    bool use64bit = false;
    int significandDigit = 0;
    if (s.Peek() == '0') {
        i = 0;
        s.TakePush();
    }
    else if (s.Peek() >= '1' && s.Peek() <= '9') {
        i = static_cast<unsigned>(s.TakePush() - '0');

        if (minus)
            while (s.Peek() >= '0' && s.Peek() <= '9') {
                if (i >= 214748364) { // 2^31 = 2147483648
                    if (i != 214748364 || s.Peek() > '8') {
                        i64 = i;
                        use64bit = true;
                        break;
                    }
                }
                i = i * 10 + static_cast<unsigned>(s.TakePush() - '0');
                significandDigit++;
            }
        else
            while (s.Peek() >= '0' && s.Peek() <= '9') {
                if (i >= 429496729) { // 2^32 - 1 = 4294967295
                    if (i != 429496729 || s.Peek() > '5') {
                        i64 = i;
                        use64bit = true;
                        break;
                    }
                }
                i = i * 10 + static_cast<unsigned>(s.TakePush() - '0');
                significandDigit++;
            }
    }
    else
        RAPIDJSON_PARSE_ERROR(kParseErrorValueInvalid, s.Tell());

    // Parse 64bit int
    bool useDouble = false;
    if (use64bit) {
        for (int nOnce = 1; nOnce; --nOnce) {}
        if (minus)
            while (s.Peek() >= '0' && s.Peek() <= '9') {
                 if (i64 >= 0x0CCCCCCCCCCCCCCCull) // 2^63 = 9223372036854775808
                    if (i64 != 0x0CCCCCCCCCCCCCCCull || s.Peek() > '8') {
                        d = static_cast<double>(i64);
                        useDouble = true;
                        break;
                    }
                i64 = i64 * 10 + static_cast<unsigned>(s.TakePush() - '0');
                significandDigit++;
            }
        else
            while (s.Peek() >= '0' && s.Peek() <= '9') {
                if (i64 >= 0x1999999999999999ull) // 2^64 - 1 = 18446744073709551615
                    if (i64 != 0x1999999999999999ull || s.Peek() > '5') {
                        d = static_cast<double>(i64);
                        useDouble = true;
                        break;
                    }
                i64 = i64 * 10 + static_cast<unsigned>(s.TakePush() - '0');
                significandDigit++;
            }
    }

    // Force double for big integer
    if (useDouble) {
        while (s.Peek() >= '0' && s.Peek() <= '9') {
            d = d * 10 + (s.TakePush() - '0');
        }
    }

    // Parse frac = decimal-point 1*DIGIT
    int expFrac = 0;
    size_t decimalPosition;
    if (Consume(s, '.')) {
        decimalPosition = s.Length();

        if (!(s.Peek() >= '0' && s.Peek() <= '9'))
            RAPIDJSON_PARSE_ERROR(kParseErrorNumberMissFraction, s.Tell());

        if (!useDouble) {
            // Use i64 to store significand in 64-bit architecture
            if (!use64bit)
                i64 = i;

            while (s.Peek() >= '0' && s.Peek() <= '9') {
                if (i64 > 0x1FFFFFFFFFFFFFull) // 2^53 - 1 for fast path
                    break;
                else {
                    i64 = i64 * 10 + static_cast<unsigned>(s.TakePush() - '0');
                    --expFrac;
                    if (i64 != 0)
                        significandDigit++;
                }
            }

            d = static_cast<double>(i64);
            useDouble = true;
        }

        while (s.Peek() >= '0' && s.Peek() <= '9') {
            if (significandDigit < 17) {
                d = d * 10.0 + (s.TakePush() - '0');
                --expFrac;
                if (d > 0.0)
                    significandDigit++;
            }
            else
                s.TakePush();
        }
    }
    else
        decimalPosition = s.Length(); // decimal position at the end of integer.

    // Parse exp = e [ minus / plus ] 1*DIGIT
    int exp = 0;
    if (Consume(s, 'e') || Consume(s, 'E')) {
        if (!useDouble) {
            d = static_cast<double>(use64bit ? i64 : i);
            useDouble = true;
        }

        bool expMinus = false;
        if (Consume(s, '+'))
            ;
        else if (Consume(s, '-'))
            expMinus = true;

        if (s.Peek() >= '0' && s.Peek() <= '9') {
            exp = static_cast<int>(s.Take() - '0');
            if (expMinus) {
                // (exp + expFrac) must not underflow int
                int maxExp = (expFrac + 2147483639) / 10;

                while (s.Peek() >= '0' && s.Peek() <= '9') {
                    exp = exp * 10 + static_cast<int>(s.Take() - '0');
                    if (exp > maxExp) {
                        while (s.Peek() >= '0' && s.Peek() <= '9')  // Consume the rest of exponent
                            s.Take();
                    }
                }
            }
            else {  // positive exp
                int maxExp = 308 - expFrac;
                while (s.Peek() >= '0' && s.Peek() <= '9') {
                    exp = exp * 10 + static_cast<int>(s.Take() - '0');
                    if (exp > maxExp)
                        RAPIDJSON_PARSE_ERROR(kParseErrorNumberTooBig, startOffset);
                }
            }
        }
        else
            RAPIDJSON_PARSE_ERROR(kParseErrorNumberMissExponent, s.Tell());

        if (expMinus)
            exp = -exp;
    }

    // Finish parsing, call event according to the type of number.
    bool cont = true;

    size_t length = s.Length();
    const char* decimal = s.Pop();  // Pop stack no matter if it will be used or not.

    if (useDouble) {
        int p = exp + expFrac;
        d = internal::StrtodNormalPrecision(d, p);

        // Use > max, instead of == inf, to fix bogus warning -Wfloat-equal
        if (d > 1.7976931348623157e+308) {
            // Overflow
            RAPIDJSON_PARSE_ERROR(kParseErrorNumberTooBig, startOffset);
        }

        cont = handler.Double(minus ? -d : d);
    }
    else if (useNanOrInf) {
        cont = handler.Double(d);
    }
    else {
        if (use64bit) {
            if (minus)
                cont = handler.Int64(static_cast<int64_t>(~i64 + 1));
            else
                cont = handler.Uint64(i64);
        }
        else {
            if (minus)
                cont = handler.Int(static_cast<int32_t>(~i + 1));
            else
                cont = handler.Uint(i);
        }
    }
    if (!cont)
        RAPIDJSON_PARSE_ERROR(kParseErrorTermination, startOffset);
}
