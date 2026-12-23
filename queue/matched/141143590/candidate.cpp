// RapidJSON GenericDocument::ParseStream for a stream over memory (document.h, reader.h), with the CRT
// allocator. RapidJSON is published under the MIT licence.
#include <stddef.h>

extern "C" void free(void* pMemory);   // 0x000000014157AA04
// iblis: differs the C runtime's own prototype
extern "C" void* __cdecl realloc(void* pMemory, size_t nSize);
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Value_141143100
{
    ~Value_141143100();   // 0x0000000141143100
};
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

class CrtAllocator {
public:
    static const bool kNeedFree = true;
    static void* Realloc(void* originalPtr, size_t originalSize, size_t newSize) {
        // do nothing to old size
        (void)originalSize;
        if (newSize == 0) {
            free(originalPtr);
            return NULL;
        }
        return realloc(originalPtr, newSize);
    }
    static void Free(void* ptr) { free(ptr); }
};

namespace internal {
class Stack {
public:
    Stack(void* allocator, size_t stackCapacity) : allocator_(allocator), ownAllocator_(0), stack_(0), stackTop_(0), stackEnd_(0), initialCapacity_(stackCapacity) {}
    ~Stack() { Destroy(); }

    void Destroy() {
        CrtAllocator::Free(stack_);
        IAllocator* pAllocator = GetAllocator();
        if (ownAllocator_)
            pAllocator->Free(ownAllocator_);
    }

    void Clear() { stackTop_ = stack_; }
    bool Empty() const { return stackTop_ == stack_; }
    void ShrinkToFit() {
        if (Empty()) {
            // If the stack is empty, completely deallocate the memory.
            CrtAllocator::Free(stack_);
            stack_ = 0;
            stackTop_ = 0;
            stackEnd_ = 0;
        }
        else
            Resize(GetSize());
    }
    void Resize(size_t newCapacity) {
        const size_t size = GetSize();  // Backup the current size
        stack_ = static_cast<char*>(CrtAllocator::Realloc(stack_, GetCapacity(), newCapacity));
        stackTop_ = stack_ + size;
        stackEnd_ = stack_ + newCapacity;
    }
    size_t GetCapacity() const { return static_cast<size_t>(stackEnd_ - stack_); }

    size_t GetSize() const { return static_cast<size_t>(stackTop_ - stack_); }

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
            sub_00000001411439D0(reinterpret_cast<Cursor_1404C5F20**>(&is), &handler);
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

    void sub_00000001411439D0(Cursor_1404C5F20** ppIs, Handler* pHandler);   // 0x00000001411439D0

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
    ~GenericValue() { reinterpret_cast<Value_141143100*>(this)->~Value_141143100(); }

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
        if (!parseResult_.IsError())
            GenericValue::operator=(*stack_.Pop<GenericValue>(1)); // Move value from stack to document
        return *this;
    }
    void ClearStack() {
        // Do we need to call destructors on the values?
        if (CrtAllocator::kNeedFree)
            while (stack_.GetSize() > 0)
                (stack_.Pop<GenericValue>(1))->~GenericValue();
        else
            stack_.Clear();
        stack_.ShrinkToFit();
    }

    GenericDocument& sub_0000000141143590(EncodedInputStream& is);

    void* allocator_;               // 0x10
    void* ownAllocator_;            // 0x18
    internal::Stack stack_;         // 0x20
    ParseResult parseResult_;       // 0x50
};

} // namespace rapidjson

// 0x0000000141143590
rapidjson::GenericDocument& rapidjson::GenericDocument::sub_0000000141143590(EncodedInputStream& is)
{
    return ParseStream(is);
}
