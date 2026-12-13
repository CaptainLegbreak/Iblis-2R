#include "D2Assert.h"

struct Entry_1403772D0
{
    char aUnk00[0x8];
    int nId;                        // 0x08
    char aUnk0C[0x158 - 0xC];
    Entry_1403772D0* pNext;         // 0x158
};

Entry_1403772D0** sub_0000000140377260(int nType, char* pOwner);   // 0x0000000140377260

// Finds the entry with the given id in the owner's list for the type; type 5 uses the owner's own list.
// 0x00000001403772D0
Entry_1403772D0* sub_00000001403772D0(char* pOwner, int nType, int nId)
// iblis: differs the function returns the entry it finds, and the owner is a byte pointer
{
    D2_ASSERT(pOwner);

    Entry_1403772D0** ppList;
    if (nType == 5)
    {
        ppList = reinterpret_cast<Entry_1403772D0**>(pOwner + 0x3630);
    }
    else
    {
        ppList = sub_0000000140377260(nType, pOwner);
    }

    if (ppList)
    {
        for (Entry_1403772D0* pEntry = *ppList; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->nId == nId)
            {
                return pEntry;
            }
        }
    }
    return nullptr;
}
