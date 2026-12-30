// iblis: std:c++17
// std::vector<std::string*>::insert of a range, from the standard library's own header.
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
#include <map>
#include <string>
#include <vector>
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
template <> [[noreturn]] void std::vector<std::string*>::_Xlength();   // 0x0000000140177220

// 0x000000014130A180
template void std::vector<std::string*>::_Insert_range(const_iterator, const_pointer, const_pointer, std::forward_iterator_tag);
