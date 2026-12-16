// Calls 0x00000001400F34E0 with the first or the second entry of the object's record, chosen by its low flag bit.
#include "D2Assert.h"

struct sub_00000001400F38F0_Entries
{
    char pad0x00[0x08];
    void* pFirst;                       // 0x08
    void* pSecond;                      // 0x10
};

struct sub_00000001400F38F0_Holder
{
    char pad0x000[0x100];
    sub_00000001400F38F0_Entries* pEntries;        // 0x100
};

struct sub_00000001400F38F0_Object
{
    unsigned char nFlags;               // 0x00
    char pad0x01[0x07];
    sub_00000001400F38F0_Holder* pHolder;          // 0x08
};

void sub_00000001400F34E0(sub_00000001400F38F0_Object* pObject, void* pEntry);   // 0x00000001400F34E0

// Inlined across files (LTCG): the holder's entry record, asserted.
inline sub_00000001400F38F0_Entries* sub_00000001400F38F0_GetEntries(sub_00000001400F38F0_Holder* pHolder)
{
    D2_ASSERT(pHolder);
    return pHolder->pEntries;
}

// 0x00000001400F38F0
void sub_00000001400F38F0(sub_00000001400F38F0_Object* pObject)
{
    sub_00000001400F34E0(pObject, (pObject->nFlags & 1) ? sub_00000001400F38F0_GetEntries(pObject->pHolder)->pFirst
                                                        : sub_00000001400F38F0_GetEntries(pObject->pHolder)->pSecond);
}
