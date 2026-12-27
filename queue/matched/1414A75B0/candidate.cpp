// Part of the C++ library's std::deque, as JsonCpp 0.5.0's Json::Reader uses it. The body is the library's own (MSVC 14.28).
// iblis: std:c++17
// iblis: eh:sc

#include <deque>
#include <memory>
#include <string>

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0
template <> __forceinline void std::allocator<char>::deallocate(char* const p, const size_t n)
{
    sub_0000000140752EC0(p, n);
}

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
        // non-original: a loop with no code; it settles that the new element's place is loaded before its members are zeroed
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


// Json::Reader::ErrorInfo
struct ErrorInfo_1414A75B0
{
    int nTokenType;            // 0x00, the token: its type, start and end
    const char* pTokenStart;   // 0x08
    const char* pTokenEnd;     // 0x10
    std::string message_;      // 0x18
    const char* extra_;        // 0x38
};

void sub_00000001414A77E0(void* pDeque);   // 0x00000001414A77E0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused argument
template <> __forceinline void std::deque<ErrorInfo_1414A75B0>::_Growmap(size_type) { sub_00000001414A77E0(this); }
template <> template <> inline void std::deque<ErrorInfo_1414A75B0>::_Emplace_back_internal<>()
{
    if ((_Myoff() + _Mysize()) % _Block_size == 0 && _Mapsize() <= (_Mysize() + _Block_size) / _Block_size)
        _Growmap(1);
    _Myoff() &= _Mapsize() * _Block_size - 1;
    size_type _Newoff = _Myoff() + _Mysize();
    size_type _Block  = _Getblock(_Newoff);
    if (_Map()[_Block] == nullptr)
        _Map()[_Block] = _Getal().allocate(_Block_size);
    ErrorInfo_1414A75B0* p = _Map()[_Block] + _Newoff % _Block_size;
    ::new (static_cast<void*>(p)) ErrorInfo_1414A75B0();
    ++_Mysize();
}
// 0x00000001414A75B0
template void std::deque<ErrorInfo_1414A75B0>::resize(size_type nSize);
