#include "D2R/Allocator.h"
struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40
extern const char g_000000014178DAD8[];   // 0x000000014178DAD8

struct Object_140C21980
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tSlot[0x38];                       // 0x18
    unsigned char bFlag;                    // 0x50
};

// Scalar deleting destructor (compiler-made in the original): clears the flag at +0x50, resets the vtable,
// releases the slot at +0x18, then frees the object when asked to.
// 0x0000000140C21980
Object_140C21980* sub_0000000140C21980(Object_140C21980* pObject, unsigned int nFlags)
{
    pObject->bFlag = 0;
    pObject->pVtbl = g_000000014178DAD8;
    sub_000000014008DC40(reinterpret_cast<TaggedSlot14008DC40*>(pObject->tSlot));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
