// RapidJSON GenericDocument::ParseStream for a stream over memory (document.h, reader.h), with the stack and pool allocator of the
// recorded functions. RapidJSON is published under the MIT licence.
#include <stddef.h>

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Control_140BBD210;
void sub_0000000140BBDAF0(Control_140BBD210* pControl, void* p);   // 0x0000000140BBDAF0
extern void* g_0000000141D0B0F0;   // 0x0000000141D0B0F0
extern _RTL_SRWLOCK g_0000000141D0B0F8;   // 0x0000000141D0B0F8
struct Value_1404CB2C0;
void sub_000000014005F410(Value_1404CB2C0* pValue);   // 0x000000014005F410
// iblis: differs the value destructor; its verified body ignores the value it is handed
struct Object_14006A120;
void sub_000000014006A120(Object_14006A120* pObject);   // 0x000000014006A120
struct Stack_1404CCE80;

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

typedef unsigned SizeType;

// A stream over memory with a known end (memorystream.h, encodedstream.h).
struct MemoryStream {
    typedef unsigned char Ch;
    Ch Peek() const { return src_ == end_ ? '\0' : *src_; }
    Ch Take() { return src_ == end_ ? '\0' : *src_++; }
    size_t Tell() const { return static_cast<size_t>(src_ - begin_); }

    const Ch* src_;     // 0x00
    const Ch* begin_;   // 0x08
    const Ch* end_;     // 0x10
};
struct EncodedInputStream {
    typedef char Ch;
    __forceinline Ch Peek() const { return (Ch)sub_00000001404C5F20((Cursor_1404C5F20**)this); }
    __forceinline Ch PeekInline() const { return (Ch)is_->Peek(); }
    __forceinline Ch Take() { return (Ch)is_->Take(); }
    __forceinline size_t Tell() const { return is_->Tell(); }

    MemoryStream* is_;
};

namespace internal {
class Stack {
public:
    Stack(void* allocator, size_t stackCapacity) : allocator_(allocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(stackCapacity) {}
    ~Stack() { sub_000000014006A120(reinterpret_cast<Object_14006A120*>(this)); }

    void Clear() { stackTop_ = stack_; }
    bool Empty() const { return stackTop_ == stack_; }
    void ShrinkToFit() {
        if (Empty()) {
            // If the stack is empty, completely deallocate the memory.
            void* p = stack_;
            AcquireSRWLockExclusive(&g_0000000141D0B0F8);
            sub_0000000140BBDAF0((Control_140BBD210*)g_0000000141D0B0F0, p);
            ReleaseSRWLockExclusive(&g_0000000141D0B0F8);
            stack_ = 0;
            stackTop_ = 0;
            stackEnd_ = 0;
        }
    }

    template<typename T>
    T* Pop(size_t count) {
        stackTop_ -= count * sizeof(T);
        return reinterpret_cast<T*>(stackTop_);
    }

    void* allocator_;
    void* ownAllocator_;
    char *stack_;
    char *stackTop_;
    char *stackEnd_;
    size_t initialCapacity_;
};
}

template<typename InputStream>
__forceinline void SkipWhitespace(InputStream& s) {
    typename InputStream::Ch c;
    while ((c = s.Peek()) == ' ' || c == '\n' || c == '\r' || c == '\t')
        s.Take();
}

enum ParseErrorCode {
    kParseErrorNone = 0,
    kParseErrorDocumentEmpty = 1,
    kParseErrorDocumentRootNotSingular = 2
};

struct ParseResult {
    ParseResult() : code_(kParseErrorNone), offset_(0) {}
    ParseResult(ParseErrorCode code, size_t offset) : code_(code), offset_(offset) {}
    bool IsError() const { return code_ != kParseErrorNone; }
    void Clear() { Set(kParseErrorNone); }
    void Set(ParseErrorCode code, size_t offset = 0) { code_ = code; offset_ = offset; }

    ParseErrorCode code_;
    size_t offset_;
};

#define RAPIDJSON_PARSE_ERROR_NORETURN(parseErrorCode, offset) SetParseError(parseErrorCode, offset)
#define RAPIDJSON_PARSE_ERROR_EARLY_RETURN(value) if (HasParseError()) { return value; }

typedef Stack_1404CCE80 Handler;

class GenericReader {
public:
    GenericReader(void* stackAllocator, size_t stackCapacity = 256) : stack_(stackAllocator, stackCapacity), parseResult_(), state_(2) {}

    __forceinline ParseResult Parse(EncodedInputStream& is, Handler& handler) {
        parseResult_.Clear();

        ClearStackOnExit scope(*this);

        SkipWhitespaceAndComments(is);
        RAPIDJSON_PARSE_ERROR_EARLY_RETURN(parseResult_);

        if (is.PeekInline() == '\0') {
            RAPIDJSON_PARSE_ERROR_NORETURN(kParseErrorDocumentEmpty, is.Tell());
            RAPIDJSON_PARSE_ERROR_EARLY_RETURN(parseResult_);
        }
        else {
            sub_00000001404CB9B0(reinterpret_cast<Cursor_1404C5F20**>(&is), &handler);
            RAPIDJSON_PARSE_ERROR_EARLY_RETURN(parseResult_);

            SkipWhitespaceAndComments(is);
            RAPIDJSON_PARSE_ERROR_EARLY_RETURN(parseResult_);

            if (is.PeekInline() != '\0') {
                RAPIDJSON_PARSE_ERROR_NORETURN(kParseErrorDocumentRootNotSingular, is.Tell());
                RAPIDJSON_PARSE_ERROR_EARLY_RETURN(parseResult_);
            }
        }

        return parseResult_;
    }

    bool HasParseError() const { return parseResult_.IsError(); }
    void SetParseError(ParseErrorCode code, size_t offset) { parseResult_.Set(code, offset); }

    void ClearStack() { stack_.Clear(); }

    struct ClearStackOnExit {
        explicit ClearStackOnExit(GenericReader& r) : r_(r) {}
        ~ClearStackOnExit() { r_.ClearStack(); }
        GenericReader& r_;
    };

    void SkipWhitespaceAndComments(EncodedInputStream& is) { SkipWhitespace(is); }

    void sub_00000001404CB9B0(Cursor_1404C5F20** ppIs, Handler* pHandler);   // 0x00000001404CB9B0

    internal::Stack stack_;         // 0x00
    ParseResult parseResult_;       // 0x30
    int state_;                     // 0x40
};

struct Data {
    unsigned long long a;
    unsigned int b;
    unsigned short c;
    unsigned short flags;
};

class GenericValue {
public:
    ~GenericValue() { sub_000000014005F410(reinterpret_cast<Value_1404CB2C0*>(this)); }

    GenericValue& operator=(GenericValue& rhs) {
        if (this != &rhs) {
            this->~GenericValue();
            RawAssign(rhs);
        }
        return *this;
    }
    void RawAssign(GenericValue& rhs) {
        data_ = rhs.data_;
        rhs.data_.flags = 0;
    }

    Data data_;
};

class GenericDocument : public GenericValue {
public:
    struct ClearStackOnExit {
        explicit ClearStackOnExit(GenericDocument& d) : d_(d) {}
        ~ClearStackOnExit() { d_.ClearStack(); }
        GenericDocument& d_;
    };

    __forceinline GenericDocument& ParseStream(EncodedInputStream& is) {
        GenericReader reader(stack_.allocator_);
        ClearStackOnExit scope(*this);
        parseResult_ = reader.Parse(is, reinterpret_cast<Handler&>(*this));
        if (parseResult_.IsError())
            return *this;
        GenericValue::operator=(*stack_.Pop<GenericValue>(1)); // Move value from stack to document
        return *this;
    }
    void ClearStack() {
        stack_.Clear();
        stack_.ShrinkToFit();
    }

    GenericDocument& sub_00000001404CB2C0(EncodedInputStream& is);

    void* allocator_;               // 0x10
    void* ownAllocator_;            // 0x18
    internal::Stack stack_;         // 0x20
    ParseResult parseResult_;       // 0x50
};

} // namespace rapidjson

// 0x00000001404CB2C0
rapidjson::GenericDocument& rapidjson::GenericDocument::sub_00000001404CB2C0(EncodedInputStream& is)
{
    return ParseStream(is);
}
