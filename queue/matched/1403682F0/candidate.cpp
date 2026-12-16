// Says whether entry nId of the owner's list is enabled: true when no entry has that id, otherwise its flag at
// +0x11 must be 1.
#include "D2Assert.h"

struct Entry_1403682F0
{
    int nId;                                // 0x00
    char _unk0x04[0x0D];
    unsigned char nState;                   // 0x11
    char _unk0x12[0x310 - 0x12];
    Entry_1403682F0* pNext;                 // 0x310
};

struct List_1403682F0
{
    Entry_1403682F0* pFirst;                // 0x00
    char _unk0x08[0x04];
    int nCount;                             // 0x0C
};

struct Owner_1403682F0
{
    char _unk0x00[0x21D8];
    List_1403682F0* pList;                  // 0x21D8
};

// 0x00000001403682F0
int sub_00000001403682F0(Owner_1403682F0* pOwner, int nId)
{
    D2_ASSERT(pOwner);
    List_1403682F0* pList = pOwner->pList;
    D2_ASSERT(pList->nCount);
    for (Entry_1403682F0* pEntry = pList->pFirst; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nId == nId)
        {
            if (pEntry->nState == 1)
                break;
            return 0;
        }
    }
    return 1;
}
