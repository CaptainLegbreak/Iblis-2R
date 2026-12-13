// Finds the entry with the key's id in a node, searching linked sub-nodes depth first.

struct Key_14062AE10
{
    int nId;
};

struct Entry_14062AE10
{
    int nId;                      // 0x00
    char aUnk04[0x10 - 0x04];
    Entry_14062AE10* pNext;              // 0x10
};

struct Node_14062AE10;

struct Link_14062AE10
{
    char aUnk00[0x08];
    Link_14062AE10* pNext;               // 0x08
    Node_14062AE10* (*pfnGetNode)();     // 0x10
};

struct Node_14062AE10
{
    char aUnk00[0x68];
    Link_14062AE10* pLinks;              // 0x68
    char aUnk70[0x88 - 0x70];
    Entry_14062AE10* pEntries;           // 0x88
};

// 0x000000014062AE10
Entry_14062AE10* sub_000000014062AE10(Key_14062AE10* pKey, Node_14062AE10* pNode)
{
    for (Entry_14062AE10* pEntry = pNode->pEntries; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nId == pKey->nId)
            return pEntry;
    }
    for (Link_14062AE10* pLink = pNode->pLinks; pLink; pLink = pLink->pNext)
    {
        Entry_14062AE10* pFound = sub_000000014062AE10(pKey, pLink->pfnGetNode());
        if (pFound)
            return pFound;
    }
    return nullptr;
}
