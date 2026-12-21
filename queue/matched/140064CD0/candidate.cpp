#include "D2R/Allocator.h"

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    static void* operator new(size_t, void* pWhere) noexcept { return pWhere; }

    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58


struct Message_140064CD0
{
    char pad00[0x10];
    unsigned int aHasBits[1];   // 0x10
    char pad14[0x4];
    ProtoString_1413B9650* pString;   // 0x18
};

extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

// assigns from text and length
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// set_ of a string field from a C string: marks it present, gives it its own string on first use, then copies the
// text in.
// 0x0000000140064CD0
void sub_0000000140064CD0(Message_140064CD0* pThis, const char* pValue)
{
    pThis->aHasBits[0] |= 1;
    if (pThis->pString == g_0000000141DEAF58)
    {
        pThis->pString = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
    }
    sub_0000000140069E00(pThis->pString, pValue, *pValue ? strlen(pValue) : 0);
}
