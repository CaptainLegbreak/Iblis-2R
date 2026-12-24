struct Handler_1408BDD90;
struct Node_1408BDD90;

struct Filter_1408BDD90
{
    virtual void Slot0();
    virtual bool Accept(Handler_1408BDD90** ppHandler, Node_1408BDD90** ppNode);
};

struct Handler_1408BDD90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Invoke(void* pTarget, void* pData, void* pReserved, void* pArg4, void* pArg5);
};

struct Entry_1408BDD90
{
    void* p00;                              // 0x00
    void* pValue;                           // 0x08
    void* p10;                              // 0x10
};

struct Node_1408BDD90
{
    char pad00[0x98];
    void* pBound;                           // 0x98
    char padA0[0x08];
    Entry_1408BDD90* pEntries;              // 0xA8
    unsigned long long nEntries;            // 0xB0
};

struct NodeList_1408BDD90
{
    Node_1408BDD90** ppNodes;               // 0x00
    unsigned long long nCount;              // 0x08
};

struct Binding_1408BDD90
{
    Handler_1408BDD90* pHandler;            // 0x00
    void* pData;                            // 0x08
    NodeList_1408BDD90* pNodes;             // 0x10
};

struct BindingList_1408BDD90
{
    Binding_1408BDD90* pBindings;           // 0x00
    unsigned long long nCount;              // 0x08
};

struct Inner_1408BDD90
{
    void* p00;                              // 0x00
    BindingList_1408BDD90* pList;           // 0x08
};

struct Owner_1408BDD90
{
    char pad00[0x18];
    Inner_1408BDD90** ppInner;              // 0x18
    char pad20[0x70 - 0x20];
    void* apTargets[3];                     // 0x70
    char pad88[0x8C - 0x88];
    unsigned int nTarget;                   // 0x8C
};

// A filter held either in place or as a pointer tagged with the low bit.
struct FilterRef_1408BDD90
{
    unsigned long long nValue;

    __forceinline Filter_1408BDD90* Get() { return (*(unsigned char*)this & 1) ? (Filter_1408BDD90*)(nValue & ~1ull) : (Filter_1408BDD90*)this; }
};

// Returns whether every bound node of the binding has a value in each of its entries.
inline bool AllBound_1408BDD90(NodeList_1408BDD90* pNodes)
{
    for (Node_1408BDD90** ppNode = pNodes->ppNodes; ppNode != pNodes->ppNodes + pNodes->nCount; ++ppNode)
    {
        Node_1408BDD90* pNode = *ppNode;
        if (pNode->pBound)
        {
            for (Entry_1408BDD90* pEntry = pNode->pEntries; pEntry != pNode->pEntries + pNode->nEntries; ++pEntry)
                if (!pEntry->pValue)
                    return false;
        }
    }
    return true;
}

// Runs each binding whose filter accepts it and whose nodes are all bound, against the current target.
// 0x00000001408BDD90
void sub_00000001408BDD90(Owner_1408BDD90* pThis, void* pUnused, FilterRef_1408BDD90* pFilter, void* pArg4, void* pArg5)
{
    void* pTarget = pThis->apTargets[pThis->nTarget];
    BindingList_1408BDD90* pList = (*pThis->ppInner)->pList;
    Binding_1408BDD90* pEnd = pList->pBindings + pList->nCount;
    for (Binding_1408BDD90* pBinding = pList->pBindings; pBinding != pEnd; ++pBinding)
    {
        Node_1408BDD90* pFirst = *pBinding->pNodes->ppNodes;
        Handler_1408BDD90* pHandler = pBinding->pHandler;
        if (!pFilter->Get()->Accept(&pHandler, &pFirst))
            continue;
        if (!AllBound_1408BDD90(pBinding->pNodes))
            continue;
        pBinding->pHandler->Invoke(pTarget, &pBinding->pData, nullptr, pArg4, pArg5);
    }
}
