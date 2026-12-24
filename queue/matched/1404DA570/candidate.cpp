// Finds the link whose target has pKey's id: first among the tree's own links at +0x70, then recursively under each
// child link at +0x68.
struct Key_1404DA570
{
    int n00;
    int nId;                                // 0x04
};

struct Link_1404DA570;
struct Tree_1404DA570
{
    char unk0x00[0x68];
    Link_1404DA570* pChildren;              // 0x68
    Link_1404DA570* pLinks;                 // 0x70
};

struct Link_1404DA570
{
    void* p00;
    Link_1404DA570* pNext;                  // 0x08
    void* (*pfnGet)();                      // 0x10
};

// 0x00000001404DA570
Link_1404DA570* sub_00000001404DA570(Key_1404DA570* pKey, Tree_1404DA570* pTree)
{
    for (Link_1404DA570* pLink = pTree->pLinks; pLink; pLink = pLink->pNext)
    {
        Key_1404DA570* pTarget = (Key_1404DA570*)pLink->pfnGet();
        if (pTarget->nId == pKey->nId)
            return pLink;
    }
    for (Link_1404DA570* pLink = pTree->pChildren; pLink; pLink = pLink->pNext)
    {
        Link_1404DA570* pFound = sub_00000001404DA570(pKey, (Tree_1404DA570*)pLink->pfnGet());
        if (pFound)
            return pFound;
    }
    return nullptr;
}
