// Finds the entry with the key's id in a node, searching linked sub-nodes depth first.

struct Key_14062ADB0
{
    int nId;
};

struct Entry_14062ADB0
{
    int nId;                      // 0x00
    char aUnk04[0x10 - 0x04];
    Entry_14062ADB0* pNext;              // 0x10
};

struct Node_14062ADB0;

struct Link_14062ADB0
{
    char aUnk00[0x08];
    Link_14062ADB0* pNext;               // 0x08
    Node_14062ADB0* (*pfnGetNode)();     // 0x10
};

struct Node_14062ADB0
{
    char aUnk00[0x68];
    Link_14062ADB0* pLinks;              // 0x68
    char aUnk70[0x80 - 0x70];
    Entry_14062ADB0* pEntries;           // 0x80
};

// 0x000000014062ADB0
Entry_14062ADB0* sub_000000014062ADB0(Key_14062ADB0* pKey, Node_14062ADB0* pNode)
{
    for (Entry_14062ADB0* pEntry = pNode->pEntries; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nId == pKey->nId)
            return pEntry;
    }
    for (Link_14062ADB0* pLink = pNode->pLinks; pLink; pLink = pLink->pNext)
    {
        Entry_14062ADB0* pFound = sub_000000014062ADB0(pKey, pLink->pfnGetNode());
        if (pFound)
            return pFound;
    }
    return nullptr;
}
