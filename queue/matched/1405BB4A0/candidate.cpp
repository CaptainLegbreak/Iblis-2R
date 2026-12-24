// Finds the entry with the key's id in a node, searching linked sub-nodes depth first.

struct Key_1405BB4A0
{
    int nId;
};

struct Entry_1405BB4A0
{
    int nId;                      // 0x00
    char aUnk04[0x10 - 0x04];
    Entry_1405BB4A0* pNext;              // 0x10
};

struct Node_1405BB4A0;

struct Link_1405BB4A0
{
    char aUnk00[0x08];
    Link_1405BB4A0* pNext;               // 0x08
    Node_1405BB4A0* (*pfnGetNode)();     // 0x10
};

struct Node_1405BB4A0
{
    char aUnk00[0x68];
    Link_1405BB4A0* pLinks;              // 0x68
    char aUnk70[0x88 - 0x70];
    Entry_1405BB4A0* pEntries;           // 0x88
};

// 0x00000001405BB4A0
Entry_1405BB4A0* sub_00000001405BB4A0(Key_1405BB4A0* pKey, Node_1405BB4A0* pNode)
{
    for (Entry_1405BB4A0* pEntry = pNode->pEntries; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nId == pKey->nId)
            return pEntry;
    }
    for (Link_1405BB4A0* pLink = pNode->pLinks; pLink; pLink = pLink->pNext)
    {
        Entry_1405BB4A0* pFound = sub_00000001405BB4A0(pKey, pLink->pfnGetNode());
        if (pFound)
            return pFound;
    }
    return nullptr;
}
