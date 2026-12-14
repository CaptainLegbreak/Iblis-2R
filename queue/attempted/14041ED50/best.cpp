#include "D2Assert.h"

struct Node_14041ED50
{
    char aUnk000[0x08];
    int nId;                                    // 0x08
    char aUnk00C[0x158 - 0x0C];
    Node_14041ED50* pNext;                      // 0x158
};

struct List_14041ED50
{
    Node_14041ED50* pFirst;                     // 0x00
};

struct Key_14041ED50
{
    int nId;                                    // 0x00
    char aUnk04[0x10 - 0x04];
};

List_14041ED50* sub_0000000140377260(int nKind, void* pOwner, int nId);   // 0x0000000140377260

// Returns true when some key in [pFirst, pLast) has no node with its id in the kind-4 list that 0x140377260 finds
// for it (or no list at all).
// 0x000000014041ED50
bool sub_000000014041ED50(Key_14041ED50* pFirst, Key_14041ED50* pLast, void** ppOwner)
{
    for (; pFirst != pLast; ++pFirst)
    {
        D2_ASSERT(*ppOwner);
        int nId = pFirst->nId;
        List_14041ED50* pList = sub_0000000140377260(4, *ppOwner, nId);
        if (!pList)
            return true;
        Node_14041ED50* pNode = pList->pFirst;
        for (; pNode; pNode = pNode->pNext)
        {
            if (pNode->nId == nId)
                break;
        }
        if (!pNode)
            return true;
    }
    return false;
}
