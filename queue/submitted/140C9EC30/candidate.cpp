#include "D2Assert.h"

struct Node_140C9EBB0
{
    char pad00[0x20];
    unsigned int nFlags;                    // 0x20, bit 0: on the second list, bit 1: held, not to be taken
    char pad24[0x30 - 0x24];
    Node_140C9EBB0* pNext;                  // 0x30
    Node_140C9EBB0* pPrev;                  // 0x38
};

extern Node_140C9EBB0* g_0000000141EAADB0;   // 0x0000000141EAADB0
extern Node_140C9EBB0* g_0000000141EAADB8;   // 0x0000000141EAADB8
extern Node_140C9EBB0* g_0000000141EAADC0;   // 0x0000000141EAADC0
extern Node_140C9EBB0* g_0000000141EAADC8;   // 0x0000000141EAADC8

// Takes a node off whichever of the two global lists its flag bit 0 names: the head goes through the take-first
// path (so a held head stays and 0 comes back), the tail and middle nodes are unlinked directly. A node on no list
// comes back unchanged.
// 0x0000000140C9EC30
Node_140C9EBB0* sub_0000000140C9EC30(void* pUnused, Node_140C9EBB0* pNode)
{
    D2_ASSERT(pNode);
    Node_140C9EBB0* pTaken = 0;
    if (pNode->nFlags & 1)
    {
        Node_140C9EBB0* pHead = g_0000000141EAADC0;
        if (!pHead)
            return pNode;
        if (pNode == pHead)
        {
            if (!(pHead->nFlags & 2))
            {
                Node_140C9EBB0* pNext = pHead->pNext;
                g_0000000141EAADC0 = pNext;
                if (pNext)
                    pNext->pPrev = 0;
                else
                    g_0000000141EAADC8 = 0;
                pHead->pNext = 0;
                pHead->pPrev = 0;
                pTaken = pHead;
            }
            return pTaken;
        }
        Node_140C9EBB0* pTail = g_0000000141EAADC8;
        if (pNode == pTail)
        {
            g_0000000141EAADC8 = pTail->pPrev;
            g_0000000141EAADC8->pNext = 0;
            pNode->pNext = 0;
            pNode->pPrev = 0;
            return pNode;
        }
    }
    else
    {
        Node_140C9EBB0* pHead = g_0000000141EAADB0;
        if (!pHead)
            return pNode;
        if (pNode == pHead)
        {
            if (!(pHead->nFlags & 2))
            {
                Node_140C9EBB0* pNext = pHead->pNext;
                g_0000000141EAADB0 = pNext;
                if (pNext)
                    pNext->pPrev = 0;
                else
                    g_0000000141EAADB8 = 0;
                pHead->pNext = 0;
                pHead->pPrev = 0;
                pTaken = pHead;
            }
            return pTaken;
        }
        Node_140C9EBB0* pTail = g_0000000141EAADB8;
        if (pNode == pTail)
        {
            g_0000000141EAADB8 = pTail->pPrev;
            g_0000000141EAADB8->pNext = 0;
            pNode->pNext = 0;
            pNode->pPrev = 0;
            return pNode;
        }
    }
    if (!pNode->pPrev && !pNode->pNext)
        return pNode;
    if (pNode->pPrev)
        pNode->pPrev->pNext = pNode->pNext;
    if (pNode->pNext)
        pNode->pNext->pPrev = pNode->pPrev;
    pNode->pNext = 0;
    pNode->pPrev = 0;
    return pNode;
}
