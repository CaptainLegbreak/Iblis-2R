// Finds the entry with the key's id in a node, searching linked sub-nodes depth first.

struct Key_1405BB440
{
    int nId;
};

struct Entry_1405BB440
{
    int nId;                      // 0x00
    char aUnk04[0x10 - 0x04];
    Entry_1405BB440* pNext;              // 0x10
};

struct Node_1405BB440;

struct Link_1405BB440
{
    char aUnk00[0x08];
    Link_1405BB440* pNext;               // 0x08
    Node_1405BB440* (*pfnGetNode)();     // 0x10
};

struct Node_1405BB440
{
    char aUnk00[0x68];
    Link_1405BB440* pLinks;              // 0x68
    char aUnk70[0x80 - 0x70];
    Entry_1405BB440* pEntries;           // 0x80
};

// 0x00000001405BB440
Entry_1405BB440* sub_00000001405BB440(Key_1405BB440* pKey, Node_1405BB440* pNode)
{
    for (Entry_1405BB440* pEntry = pNode->pEntries; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nId == pKey->nId)
            return pEntry;
    }
    for (Link_1405BB440* pLink = pNode->pLinks; pLink; pLink = pLink->pNext)
    {
        Entry_1405BB440* pFound = sub_00000001405BB440(pKey, pLink->pfnGetNode());
        if (pFound)
            return pFound;
    }
    return nullptr;
}
