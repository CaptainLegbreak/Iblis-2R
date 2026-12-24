struct Node_14072A670;

struct alignas(16) Element_14072A670
{
    float aFirst[8];                        // 0x00
    Node_14072A670* pOwner;                 // 0x20
    int nNewIndex;                          // 0x28
    int nPad2C;                             // 0x2C
    float aSecond[8];                       // 0x30
};

struct Node_14072A670
{
    void* p00;                              // 0x00
    Element_14072A670* pElement;            // 0x08
    char unk0x10[0x10];
    Node_14072A670* pNext;                  // 0x20
};

struct List_14072A670
{
    void* p00;                              // 0x00
    Node_14072A670* pHead;                  // 0x08  a ring
    char unk0x10[0x10];
    List_14072A670* pNext;                  // 0x20
};

struct Mesh_14072A670
{
    void* p00;                              // 0x00
    Element_14072A670* pElements;           // 0x08
    int nElements;                          // 0x10
    char unk0x14[0x10];
    int nLists;                             // 0x24
    char unk0x28[0x14];
    int nNodes;                             // 0x3C
    char unk0x40[8];
    List_14072A670* pLists;                 // 0x48

    void Compact();
};

// Drops the elements no node uses: marks the used ones through the lists (counting lists and nodes again), numbers
// them, points the nodes at the new places and packs the array.
// 0x000000014072A670
void Mesh_14072A670::Compact()
{
    for (int i = 0; i < nElements; ++i)
    {
        pElements[i].nNewIndex = -1;
        pElements[i].pOwner = nullptr;
    }
    nLists = 0;
    nNodes = 0;
    for (List_14072A670* pList = pLists; pList; pList = pList->pNext)
    {
        Node_14072A670* pNode = pList->pHead;
        do
        {
            pNode->pElement->pOwner = pNode;
            pNode = pNode->pNext;
            ++nNodes;
        } while (pNode != pList->pHead);
        ++nLists;
    }
    int nNew = 0;
    for (int i = 0; i < nElements; ++i)
    {
        if (pElements[i].pOwner)
            pElements[i].nNewIndex = nNew++;
    }
    for (List_14072A670* pList = pLists; pList; pList = pList->pNext)
    {
        Node_14072A670* pNode = pList->pHead;
        do
        {
            pNode->pElement = &pElements[pNode->pElement->nNewIndex];
            pNode = pNode->pNext;
        } while (pNode != pList->pHead);
    }
    for (int i = 0; i < nElements; ++i)
    {
        const int nIndex = pElements[i].nNewIndex;
        if (nIndex >= 0)
            pElements[nIndex] = pElements[i];
    }
    nElements = nNew;
}
