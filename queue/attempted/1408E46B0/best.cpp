// EnTT 3.6 (MIT) meta_factory::conv<String>() for const char*: the conversion lambda, as a plain function.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with a 0x10-character buffer of its own; the capacity's top bit marks that buffer.
struct String_1408E7980
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x18];                         // 0x18

    String_1408E7980(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000FULL;
        aBuffer[0] = 0;
        unsigned long long nLength = 0;
        if (*pText)
        {
            nLength = strlen(pText);
            nCapacity = 0x8000000000000010ULL;
            sub_000000014005CEC0((String_14005CEC0*)this, nLength);
            if (nLength)
                memcpy(pData, pText, nLength);
        }
        else
        {
            nCapacity = 0x8000000000000010ULL;
            sub_000000014005CEC0((String_14005CEC0*)this, 0);
        }
        pData[nLength] = 0;
        nSize = nLength;
    }
    String_1408E7980(String_1408E7980&& other);   // 0x00000001408E7980
    ~String_1408E7980()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
            GetAllocator()->Free(pData);
    }
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }
};

template<> const void* entt::any::basic_vtable<String_1408E7980>(const operation, const any&, const void*);   // 0x00000001408F5DF0
template<> entt::internal::meta_type_node* entt::internal::meta_node<String_1408E7980>::resolve() noexcept;   // 0x00000001408E7130

// 0x00000001408E46B0
entt::meta_any sub_00000001408E46B0(const void* pInstance)
{
    return static_cast<String_1408E7980>(*static_cast<const char* const*>(pInstance));
}
