#include "D2R/Allocator.h"
// A deleter: destroys the object in place (base vtable, then its member at +0x40 and its tagged slot at +0x18) and gives its memory
// back to the default allocator.

struct TaggedSlot14007E4D0
{
    unsigned long long nValue;
};

struct Member40_140BAB9B0
{
    char unk0x00[0x08];
};

struct Object140BAB9B0
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];                 // 0x08
    TaggedSlot14007E4D0 tSlot;          // 0x18
    char unk0x20[0x20];                 // 0x20
    Member40_140BAB9B0 tMember40;       // 0x40
};

extern const char g_00000001416A03B0[];   // 0x00000001416A03B0
struct Array_14005E9D0;
void sub_000000014005E9D0(Array_14005E9D0* pArray);   // 0x000000014005E9D0
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0

// 0x0000000140BAB9B0
void sub_0000000140BAB9B0(void* pThis, Object140BAB9B0* pObject)
{
    if (pObject)
    {
        pObject->pVtbl = g_00000001416A03B0;
        sub_000000014005E9D0((Array_14005E9D0*)&pObject->tMember40);
        sub_000000014007E4D0(&pObject->tSlot);
        GetAllocator()->Free(pObject);
    }
}
