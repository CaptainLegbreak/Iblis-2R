struct Handler_14092F600;
struct Node_14092F600;

struct Filter_14092F600
{
    virtual void Slot0();
    virtual bool Accept(Handler_14092F600** ppHandler, Node_14092F600** ppNode);
};

struct Handler_14092F600
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Invoke(void* pTarget, void* pData, void* pReserved, void* pArg4, void* pArg5);
};

struct Entry_14092F600
{
    void* p00;                              // 0x00
    void* pValue;                           // 0x08
    void* p10;                              // 0x10
};

struct Node_14092F600
{
    char pad00[0x98];
    void* pBound;                           // 0x98
    char padA0[0x08];
    Entry_14092F600* pEntries;              // 0xA8
    unsigned long long nEntries;            // 0xB0
};

struct NodeList_14092F600
{
    Node_14092F600** ppNodes;               // 0x00
    unsigned long long nCount;              // 0x08
};

struct Binding_14092F600
{
    Handler_14092F600* pHandler;            // 0x00
    void* pData;                            // 0x08
    NodeList_14092F600* pNodes;             // 0x10
};

struct BindingList_14092F600
{
    Binding_14092F600* pBindings;           // 0x00
    unsigned long long nCount;              // 0x08
};

struct Inner_14092F600
{
    void* p00;                              // 0x00
    BindingList_14092F600* pList;           // 0x08
};

struct Owner_14092F600
{
    char pad00[0x18];
    Inner_14092F600** ppInner;              // 0x18
    char pad20[0x70 - 0x20];
    void* apTargets[3];                     // 0x70
    char pad88[0x8C - 0x88];
    unsigned int nTarget;                   // 0x8C
};

// A filter held either in place or as a pointer tagged with the low bit.
struct FilterRef_14092F600
{
    unsigned long long nValue;

    __forceinline Filter_14092F600* Get() { return (*(unsigned char*)this & 1) ? (Filter_14092F600*)(nValue & ~1ull) : (Filter_14092F600*)this; }
};

// Returns whether every bound node of the binding has a value in each of its entries.
inline bool AllBound_14092F600(NodeList_14092F600* pNodes)
{
    for (Node_14092F600** ppNode = pNodes->ppNodes; ppNode != pNodes->ppNodes + pNodes->nCount; ++ppNode)
    {
        Node_14092F600* pNode = *ppNode;
        if (pNode->pBound)
        {
            for (Entry_14092F600* pEntry = pNode->pEntries; pEntry != pNode->pEntries + pNode->nEntries; ++pEntry)
                if (!pEntry->pValue)
                    return false;
        }
    }
    return true;
}

// Runs each binding whose filter accepts it and whose nodes are all bound, against the current target.
// 0x000000014092F600
void sub_000000014092F600(Owner_14092F600* pThis, void* pUnused, FilterRef_14092F600* pFilter, void* pArg4, void* pArg5)
{
    void* pTarget = pThis->apTargets[pThis->nTarget];
    BindingList_14092F600* pList = (*pThis->ppInner)->pList;
    Binding_14092F600* pEnd = pList->pBindings + pList->nCount;
    for (Binding_14092F600* pBinding = pList->pBindings; pBinding != pEnd; ++pBinding)
    {
        Node_14092F600* pFirst = *pBinding->pNodes->ppNodes;
        Handler_14092F600* pHandler = pBinding->pHandler;
        if (!pFilter->Get()->Accept(&pHandler, &pFirst))
            continue;
        if (!AllBound_14092F600(pBinding->pNodes))
            continue;
        pBinding->pHandler->Invoke(pTarget, &pBinding->pData, nullptr, pArg4, pArg5);
    }
}
