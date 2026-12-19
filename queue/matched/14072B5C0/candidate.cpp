#include "D2R/Allocator.h"
// Returns the message's sub-message at 0x30, creating an empty one on the default heap first when it has none;
// marks the field present.
#include <new>

extern const char g_00000001417511C0[];   // 0x00000001417511C0

#pragma pack(push, 4)
struct Sub_14072B5C0
{
    const void* pVtbl;            // 0x00
    void* p08;                    // 0x08
    int n10;                      // 0x10
    long long n14;                // 0x14
    int n1C;

    Sub_14072B5C0() : pVtbl(g_00000001417511C0), p08(0)
    {
        n14 = 0;
        n10 = 0;
    }
};
#pragma pack(pop)

struct Message_14072B5C0
{
    char unk0x00[0x10];
    unsigned int nHasBits;        // 0x10
    char unk0x14[0x1C];
    Sub_14072B5C0* pSub;          // 0x30
};

// 0x000000014072B5C0
Sub_14072B5C0* sub_000000014072B5C0(Message_14072B5C0* pThis)
{
    pThis->nHasBits |= 8;
    if (!pThis->pSub)
    {
        void* pMemory = GetAllocator()->Allocate(0x20, 0x10);
        pThis->pSub = pMemory ? new (pMemory) Sub_14072B5C0() : 0;
    }
    return pThis->pSub;
}
