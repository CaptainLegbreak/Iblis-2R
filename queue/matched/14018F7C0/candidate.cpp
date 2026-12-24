#include "D2Assert.h"

struct Entry_14018F7C0 {
    short* pName;                  // 0x00
    Entry_14018F7C0* pNext;        // 0x08
    unsigned char pad10[0x20];
    int nState;                    // 0x30
    unsigned char pad34[0x18];
    int nId;                       // 0x44
};

struct List_14018F7C0 {
    Entry_14018F7C0* pHead;        // 0x00
};

struct Owner_14018F7C0 {
    unsigned char pad00[0x100];
    List_14018F7C0* pList;         // 0x100
};

int sub_0000000140184CF0(Owner_14018F7C0* pOwner);   // 0x0000000140184CF0

// Finds the first entry with an empty name and no id, and runs sub_140184CF0 with that entry's state set to 5.
// 0x000000014018F7C0
int sub_000000014018F7C0(Owner_14018F7C0* pOwner)
{
    D2_ASSERT(pOwner);
    if (pOwner->pList)
    {
        for (Entry_14018F7C0* pEntry = pOwner->pList->pHead; pEntry; pEntry = pEntry->pNext)
        {
            if (*pEntry->pName == 0 && pEntry->nId == -1)
            {
                int nState = pEntry->nState;
                pEntry->nState = 5;
                int nResult = sub_0000000140184CF0(pOwner);
                pEntry->nState = nState;
                return nResult;
            }
        }
    }
    return 0;
}
