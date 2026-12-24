// Looks a name up in a packed byte trie and returns its 16-bit value, or 0 when the name is not in it. The first
// letter is found by binary search over the 52 root offsets; each node's first byte holds its letter (bit 7 set for
// a node with one child that follows it), a branching node's second byte holds its child count (bit 7 set when the
// node ends a name, its value in the next two bytes), then the children's big-endian offsets.
extern const unsigned char g_000000014157EBE0[];   // 0x000000014157EBE0

static __forceinline const unsigned char* Node_1409907E0(const unsigned char* pOffset)
{
    return g_000000014157EBE0 + (((unsigned long long)pOffset[0] << 8) | pOffset[1]);
}

static __forceinline const unsigned char* FindRoot_1409907E0(int c)
{
    const unsigned char* pRoots = g_000000014157EBE0 + 2;
    int nLow = 0;
    int nHigh = 52;
    while (nLow < nHigh)
    {
        int nMid = (nLow + nHigh) >> 1;
        const unsigned char* pNode = Node_1409907E0(&pRoots[nMid * 2]);
        int k = pNode[0] & 0x7F;
        if (k == c)
            return pNode;
        if (k < c)
            nLow = nMid + 1;
        else
            nHigh = nMid;
    }
    return nullptr;
}

// 0x00000001409907E0
int sub_00000001409907E0(const char* pText, const char* pEnd)
{
    if (!pText || pText >= pEnd)
        return 0;
    const unsigned char* pNode = FindRoot_1409907E0(*pText++);
    if (!pNode)
        return 0;
    while (pText < pEnd)
    {
        int c = *pText++;
        const unsigned char* pNext = pNode + 1;
        if ((signed char)pNode[0] < 0)
        {
            pNode = pNext;
            if (c != (pNode[0] & 0x7F))
                return 0;
        }
        else
        {
            int nChildren = pNext[0] & 0x7F;
            if ((signed char)pNext[0] < 0)
                pNext += 2;
            ++pNext;
            for (;;)
            {
                if (nChildren <= 0)
                    return 0;
                const unsigned char* pChild = Node_1409907E0(pNext);
                if (c == (pChild[0] & 0x7F))
                {
                    pNode = pChild;
                    break;
                }
                --nChildren;
                pNext += 2;
            }
        }
    }
    if ((signed char)pNode[0] < 0 || (signed char)pNode[1] >= 0)
        return 0;
    return (pNode[2] << 8) | pNode[3];
}
