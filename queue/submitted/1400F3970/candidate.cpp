// Calls 0x1400F3560 with the first or the second entry of the object's record, chosen by its low flag bit.
#include "D2Assert.h"

struct sub_00000001400F3970_Entries
{
    char pad0x00[0x08];
    void* pFirst;                       // 0x08
    void* pSecond;                      // 0x10
};

struct sub_00000001400F3970_Holder
{
    char pad0x000[0x100];
    sub_00000001400F3970_Entries* pEntries;        // 0x100
};

struct sub_00000001400F3970_Object
{
    unsigned char nFlags;               // 0x00
    char pad0x01[0x07];
    sub_00000001400F3970_Holder* pHolder;          // 0x08
};

void sub_00000001400F3560(sub_00000001400F3970_Object* pObject, void* pEntry);   // 0x00000001400F3560

// Inlined across files (LTCG): the holder's entry record, asserted.
inline sub_00000001400F3970_Entries* sub_00000001400F3970_GetEntries(sub_00000001400F3970_Holder* pHolder)
{
    D2_ASSERT(pHolder);
    return pHolder->pEntries;
}

// 0x00000001400F3970
void sub_00000001400F3970(sub_00000001400F3970_Object* pObject)
{
    sub_00000001400F3560(pObject, (pObject->nFlags & 1) ? sub_00000001400F3970_GetEntries(pObject->pHolder)->pFirst
                                                        : sub_00000001400F3970_GetEntries(pObject->pHolder)->pSecond);
}
