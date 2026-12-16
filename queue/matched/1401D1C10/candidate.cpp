#include "D2Assert.h"

struct Entry_1401D1C10 {
    short* pName;                  // 0x00
    Entry_1401D1C10* pNext;        // 0x08
    unsigned char pad10[0x20];
    int nState;                    // 0x30
    unsigned char pad34[0x10];
    int nId;                       // 0x44
};

struct List_1401D1C10 {
    Entry_1401D1C10* pHead;        // 0x00
};

struct Owner_1401D1C10 {
    unsigned char pad00[0x100];
    List_1401D1C10* pList;         // 0x100
};

int sub_00000001401BC110(Owner_1401D1C10* pOwner);   // 0x00000001401BC110

// Finds the first entry with an empty name and no id, and runs sub_1401BC110 with that entry's state set to 5.
// 0x00000001401D1C10
int sub_00000001401D1C10(Owner_1401D1C10* pOwner)
{
    D2_ASSERT(pOwner);
    if (pOwner->pList)
    {
        for (Entry_1401D1C10* pEntry = pOwner->pList->pHead; pEntry; pEntry = pEntry->pNext)
        {
            if (*pEntry->pName == 0 && pEntry->nId == -1)
            {
                int nState = pEntry->nState;
                pEntry->nState = 5;
                int nResult = sub_00000001401BC110(pOwner);
                pEntry->nState = nState;
                return nResult;
            }
        }
    }
    return 0;
}
