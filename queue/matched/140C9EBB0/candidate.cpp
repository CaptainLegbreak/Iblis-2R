struct Node_140C9EBB0
{
    char pad00[0x20];
    unsigned int nFlags;                    // 0x20, bit 1: held, not to be taken
    char pad24[0x30 - 0x24];
    Node_140C9EBB0* pNext;                  // 0x30
    Node_140C9EBB0* pPrev;                  // 0x38
};

extern Node_140C9EBB0* g_0000000141EAADB0;   // 0x0000000141EAADB0
extern Node_140C9EBB0* g_0000000141EAADB8;   // 0x0000000141EAADB8
extern Node_140C9EBB0* g_0000000141EAADC0;   // 0x0000000141EAADC0
extern Node_140C9EBB0* g_0000000141EAADC8;   // 0x0000000141EAADC8

// Takes the first node off one of two global lists (head and tail pairs at 0x141EAADB0 and 0x141EAADC0),
// unless the list is empty or its first node is held.
// 0x0000000140C9EBB0
Node_140C9EBB0* sub_0000000140C9EBB0(void* pUnused, int bSecond)
{
    Node_140C9EBB0* pNode;
    if (bSecond)
    {
        pNode = g_0000000141EAADC0;
        if (!pNode || (pNode->nFlags & 2))
            return 0;
        Node_140C9EBB0* pNext = pNode->pNext;
        g_0000000141EAADC0 = pNext;
        if (pNext)
            pNext->pPrev = 0;
        else
            g_0000000141EAADC8 = 0;
    }
    else
    {
        pNode = g_0000000141EAADB0;
        if (!pNode || (pNode->nFlags & 2))
            return 0;
        Node_140C9EBB0* pNext = pNode->pNext;
        g_0000000141EAADB0 = pNext;
        if (pNext)
            pNext->pPrev = 0;
        else
            g_0000000141EAADB8 = 0;
    }
    pNode->pNext = 0;
    pNode->pPrev = 0;
    return pNode;
}
