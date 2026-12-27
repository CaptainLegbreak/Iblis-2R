// Json::Reader::addError from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its class cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain.
// iblis: eh:sc
// iblis: std:c++17

#include <deque>
#include <memory>
#include <string>

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0
template <> __forceinline void std::allocator<char>::deallocate(char* const p, const size_t n)
{
    sub_0000000140752EC0(p, n);
}
// `__declspec(noalias)` on the string's assign and copy constructor is non-original: whole-program optimization saw that
// neither keeps the pointers it gets, so the token is not read again from the local.
template <> __declspec(noalias) std::string& std::string::assign(const char* pText, size_t nLength);   // 0x0000000140752A90
__declspec(noalias) void String_140B46CB0(std::string* pThis, const std::string* pOther);   // 0x0000000140B46FA0
// iblis: differs the library's std::string copy constructor, on the library's own class

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        // non-original: a loop with no code; it settles which registers hold the block map and the slot offset in push_back
        int nCount = 0;
        int& nTwice = nCount;
        for (; nTwice < 2; ++nTwice) {}
    }
    return g_pAllocator;
}

// The game's operator new, inlined everywhere by link-time code generation.
inline void* __cdecl operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
inline void* __cdecl operator new[](size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
void __cdecl operator delete(void* pMemory) noexcept;   // 0x00000001405462D0
inline void __cdecl operator delete[](void* pMemory) noexcept { operator delete(pMemory); }


class Reader
{
public:
    typedef char Char;
    typedef const Char* Location;

    struct Token
    {
        int type_;                          // 0x00
        Location start_;                    // 0x08
        Location end_;                      // 0x10
    };
    class ErrorInfo
    {
    public:
        Token token_;                       // 0x00
        std::string message_;               // 0x18
        Location extra_;                    // 0x38
    };
    typedef std::deque<ErrorInfo> Errors;

    bool addError(const std::string& message, Token& token, Location extra);

    void* nodes_[5];                        // 0x00
    Errors errors_;                         // 0x28
};

void sub_00000001414A77E0(void* pDeque);   // 0x00000001414A77E0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused argument
// The implicit copy constructor of ErrorInfo, with the string's copy constructor under its plain address.
template <> template <> __forceinline void std::_Default_allocator_traits<std::allocator<Reader::ErrorInfo>>::construct<Reader::ErrorInfo, const Reader::ErrorInfo&>(
    std::allocator<Reader::ErrorInfo>&, Reader::ErrorInfo* const p, const Reader::ErrorInfo& tOther)
{
    p->token_ = tOther.token_;
    String_140B46CB0(&p->message_, &tOther.message_);
    p->extra_ = tOther.extra_;
}
template <> __forceinline void std::deque<Reader::ErrorInfo>::_Growmap(size_type) { sub_00000001414A77E0(this); }

// 0x00000001414A6C70
bool Reader::addError(const std::string& message, Token& token, Location extra)
{
    ErrorInfo info;
    info.token_ = token;
    info.message_ = message;
    info.extra_ = extra;
    errors_.push_back(info);
    return false;
}
