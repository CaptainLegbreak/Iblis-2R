// iblis: std:c++17
// std::wstring::append, from the standard library's own header.
#define _HAS_EXCEPTIONS 0
#include <new>
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
struct IAllocator
{
    virtual ~IAllocator() {}
    virtual void* Allocate(size_t nSize, size_t nAlignment) = 0;
    virtual void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) = 0;
    virtual int Slot3() = 0;
    virtual void Free(void* pMemory) = 0;
    virtual size_t GetSize(void* pMemory) = 0;
};
struct DefaultAllocator : IAllocator
{
    void* Allocate(size_t nSize, size_t nAlignment) override;                     // 0x0000000140B42F80
    void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) override;    // 0x0000000140B42FD0
    int Slot3() override;                                                          // 0x0000000140078600
    void Free(void* pMemory) override;                                             // 0x0000000140B430B0
    size_t GetSize(void* pMemory) override;                                        // 0x0000000140B430C0
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;              // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
        g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
    return g_pAllocator;
}
void operator delete(void* pMemory, size_t nSize) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
void* operator new(size_t nSize)
{
    void* pNew = GetAllocator()->Allocate(nSize, 16);
    if (!pNew)
        return nullptr;
    return pNew;
}
#include <string>
// The parts of the standard library that the game calls through shared copies.
namespace std
{
[[noreturn]] void __cdecl _Xlength_error(const char* szMessage);   // 0x00000001414B8D88
[[noreturn]] void __cdecl _Xout_of_range(const char* szMessage);   // 0x00000001414B8DAC
extern _Prhand _Raise_handler;   // 0x0000000141C76418
// iblis: differs the standard library's own declaration in <exception>
template <> void _Deallocate<16>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> __declspec(allocator) void* _Allocate<16>(const size_t nBytes);   // 0x0000000140752F30
}

// The game holds this copy beside the one the runtime library brings along (0x1414D1730); traits of their own keep
// the two names apart.
struct WideTraits_1412A8AA0 : std::char_traits<wchar_t>
{
};
typedef std::basic_string<wchar_t, WideTraits_1412A8AA0> Text_1412A8AA0;

// 0x00000001412A8AA0
template Text_1412A8AA0& Text_1412A8AA0::append(const wchar_t*, size_type);
