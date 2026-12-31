unsigned int sub_0000000140B577D0(const char* szKey);   // 0x0000000140B577D0
// iblis: differs returns the hash that its tail call computes; the verified body is declared void
int sub_00000001414E6E40(const char* szLeft, const char* szRight);   // 0x00000001414E6E40

// Storm's intrusive list link. The second word is the next object, or marks the end of the list with its lowest bit or as zero.
struct Link_1401F48F0
{
    Link_1401F48F0* pPrevLink;                  // 0x00
    unsigned long long nNext;                   // 0x08

    int IsEnd() const
    {
        int bEnd;
        if ((static_cast<long long>(nNext) & 1) || !nNext)
            bEnd = 1;
        else
            bEnd = 0;
        return bEnd;
    }
    void* Next() const
    {
        if (IsEnd())
            return nullptr;
        return reinterpret_cast<void*>(nNext);
    }
};

struct Node_1401F48F0
{
    unsigned int nHash;                         // 0x00
    char aUnk04[0x24];
    const char* szKey;                          // 0x28
};

struct List_1401F48F0
{
    int nLinkOffset;                            // 0x00
    Link_1401F48F0 tEnd;                        // 0x08

    Node_1401F48F0* Head() const { return static_cast<Node_1401F48F0*>(tEnd.Next()); }
    Node_1401F48F0* RawNext(Node_1401F48F0* pNode) const
    {
        return reinterpret_cast<Node_1401F48F0*>(reinterpret_cast<Link_1401F48F0*>(reinterpret_cast<char*>(pNode) + nLinkOffset)->nNext);
    }
};

// True when a stepping pointer has reached the list's end.
inline int IsEnd(const void* p) { return (reinterpret_cast<long long>(p) & 1) || !p; }
struct Table_1401F48F0
{
    char aUnk00[0x30];
    List_1401F48F0* pSlots;                     // 0x30
    char aUnk38[8];
    unsigned int nMask;                         // 0x40
};

// Finds the node with this key in its slot of the hash table.
// 0x00000001401F48F0
Node_1401F48F0* sub_00000001401F48F0(Table_1401F48F0* pTable, const char* szKey)
{
    if (pTable->nMask == 0xFFFFFFFF)
        return nullptr;
    const unsigned int nHash = sub_0000000140B577D0(szKey);
    List_1401F48F0* const& pList = &pTable->pSlots[nHash & pTable->nMask];
    Node_1401F48F0* pNode = pList->Head();
    while (!IsEnd(pNode))
    {
        Node_1401F48F0* const& pNext = pList->RawNext(pNode);
        if (pNode->nHash == nHash && !sub_00000001414E6E40(pNode->szKey, szKey))
            return pNode;
        pNode = pNext;
    }
    return nullptr;
}
