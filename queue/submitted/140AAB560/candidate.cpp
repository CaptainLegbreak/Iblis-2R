struct Huffman_140AABAA0;
struct HuffNode_140AABAA0;

// Storm's intrusive list link. The second word is the next object, or marks the end of the list with its lowest bit or as zero.
struct Link_140AADCC0
{
    Link_140AADCC0* pPrevLink;                  // 0x00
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

struct HuffNode_140AABAA0
{
    Link_140AADCC0 tLink;                       // 0x00
    int nSymbol;                                // 0x10
    unsigned int nWeight;                       // 0x14
    HuffNode_140AABAA0* pParent;                // 0x18
    HuffNode_140AABAA0* pChild;                 // 0x20
};

struct List_140AADCC0
{
    int nLinkOffset;                            // 0x00
    Link_140AADCC0 tTerminator;                 // 0x08

    HuffNode_140AABAA0* Head() const { return static_cast<HuffNode_140AABAA0*>(tTerminator.Next()); }
    void LinkNode(Link_140AADCC0* pObject, unsigned int nLinkType, Link_140AADCC0* pExisting);   // 0x0000000140AADCC0
};

struct Huffman_140AABAA0
{
    int n00;                                    // 0x00
    int nSwaps;                                 // 0x04
    HuffNode_140AABAA0 aNodes[515];             // 0x08
    List_140AADCC0 tFree;                       // 0x5080
    List_140AADCC0 tList;                       // 0x5098
    unsigned int nUsedNodes;                    // 0x50B0
    HuffNode_140AABAA0* aSymbols[257];          // 0x50B8

    // A node from the free list, or the next unused one, put at the front of the list of all nodes.
    __forceinline HuffNode_140AABAA0* NewNode()
    {
        HuffNode_140AABAA0* pNode = reinterpret_cast<HuffNode_140AABAA0*>(tFree.tTerminator.nNext);
        if ((reinterpret_cast<long long>(pNode) & 1) || !pNode)
            pNode = &aNodes[nUsedNodes++];
        tList.LinkNode(&pNode->tLink, 1, nullptr);
        pNode->pParent = nullptr;
        pNode->pChild = nullptr;
        return pNode;
    }
};
void sub_0000000140AABAA0(Huffman_140AABAA0* pThis, HuffNode_140AABAA0* pNode);   // 0x0000000140AABAA0
// iblis: differs the same record under this unit's own type name

// Adds a symbol to the adaptive Huffman tree: the lightest leaf becomes a branch with a copy of itself and the new symbol below it.
// 0x0000000140AAB560
void sub_0000000140AAB560(Huffman_140AABAA0* pThis, int nSymbol)
{
    HuffNode_140AABAA0* const pLast = pThis->tList.Head();
    HuffNode_140AABAA0* const pCopy = pThis->NewNode();
    pCopy->nSymbol = pLast->nSymbol;
    pCopy->nWeight = pLast->nWeight;
    pCopy->pParent = pLast;
    pThis->aSymbols[pCopy->nSymbol] = pCopy;
    HuffNode_140AABAA0* const pNew = pThis->NewNode();
    pNew->nSymbol = nSymbol;
    pNew->nWeight = 0;
    pNew->pParent = pLast;
    pThis->aSymbols[nSymbol] = pNew;
    pLast->pChild = pNew;
    sub_0000000140AABAA0(pThis, pNew);
}
