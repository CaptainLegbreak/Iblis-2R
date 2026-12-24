#include "D2R/Allocator.h"

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    static void* operator new(size_t, void* pWhere) noexcept { return pWhere; }

    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30


struct Message_14005FDD0
{
    char pad00[0x10];
    unsigned int aHasBits[1];   // 0x10
    char pad14[0x4];
    ProtoString_14132B2C0* pString;   // 0x18
};

extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

// assigns from text and length
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// set_ of a string field from a C string: marks it present, gives it its own string on first use, then copies the
// text in.
// 0x000000014005FDD0
void sub_000000014005FDD0(Message_14005FDD0* pThis, const char* pValue)
{
    pThis->aHasBits[0] |= 1;
    if (pThis->pString == g_0000000141CFBD30)
    {
        pThis->pString = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
    }
    ((String_1400357E0*)(pThis->pString))->assign(pValue, *pValue ? strlen(pValue) : 0);
}
