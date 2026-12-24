#include "D2R/Allocator.h"
struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
extern const char g_00000001416A0660[];   // 0x00000001416A0660

struct Object_140BA6CB0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tSlot[0x38];                       // 0x18
    unsigned char bFlag;                    // 0x50
};

// Scalar deleting destructor (compiler-made in the original): clears the flag at +0x50, resets the vtable,
// releases the slot at +0x18, then frees the object when asked to.
// 0x0000000140BA6CB0
Object_140BA6CB0* sub_0000000140BA6CB0(Object_140BA6CB0* pObject, unsigned int nFlags)
{
    pObject->bFlag = 0;
    pObject->pVtbl = g_00000001416A0660;
    sub_000000014007E4D0(reinterpret_cast<TaggedSlot14007E4D0*>(pObject->tSlot));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
