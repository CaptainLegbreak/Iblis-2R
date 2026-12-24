#include "D2R/Allocator.h"
struct TaggedSlot14007E4D0
{
    unsigned long long nValue;
};

struct Object_0000000140BACD10
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];                 // 0x08
    TaggedSlot14007E4D0 tSlot;          // 0x18
    char unk0x20[0x30];
    bool bSet;                          // 0x50
};

struct Holder_0000000140BACD10
{
    char unk0x00[0x10];
    Object_0000000140BACD10* pObject;      // 0x10
};

extern const char g_00000001416A0660[];   // 0x00000001416A0660
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0

// Deletes the held object: base vtable, clears its flag at +0x50, destroys the tagged slot at +0x18 and frees it.
// 0x0000000140BACD10
void sub_0000000140BACD10(Holder_0000000140BACD10* pHolder)
{
    Object_0000000140BACD10* pObject = pHolder->pObject;
    if (pObject)
    {
        pObject->pVtbl = g_00000001416A0660;
        pObject->bSet = false;
        sub_000000014007E4D0(&pObject->tSlot);
        GetAllocator()->Free(pObject);
    }
}
