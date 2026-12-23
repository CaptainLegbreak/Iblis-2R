#include "D2R/Allocator.h"
// A deleter: destroys the object in place (base vtable, then its member at +0x40 and its tagged slot at +0x18) and gives its memory
// back to the default allocator.

struct TaggedSlot14008DC40
{
    unsigned long long nValue;
};

struct Member40_140C26650
{
    char unk0x00[0x08];
};

struct Object140C26650
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];                 // 0x08
    TaggedSlot14008DC40 tSlot;          // 0x18
    char unk0x20[0x20];                 // 0x20
    Member40_140C26650 tMember40;       // 0x40
};

extern const char g_000000014178D8B0[];   // 0x000000014178D8B0
struct Array_140C263E0;
void sub_0000000140C263E0(Array_140C263E0* pArray);   // 0x0000000140C263E0
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40

// 0x0000000140C26650
void sub_0000000140C26650(void* pThis, Object140C26650* pObject)
{
    if (pObject)
    {
        pObject->pVtbl = g_000000014178D8B0;
        sub_0000000140C263E0((Array_140C263E0*)&pObject->tMember40);
        sub_000000014008DC40(&pObject->tSlot);
        GetAllocator()->Free(pObject);
    }
}
