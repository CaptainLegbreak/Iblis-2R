// Finds the link whose target has pKey's id: first among the tree's own links at +0x70, then recursively under each
// child link at +0x68.
struct Key_140548DC0
{
    int n00;
    int nId;                                // 0x04
};

struct Link_140548DC0;
struct Tree_140548DC0
{
    char unk0x00[0x68];
    Link_140548DC0* pChildren;              // 0x68
    Link_140548DC0* pLinks;                 // 0x70
};

struct Link_140548DC0
{
    void* p00;
    Link_140548DC0* pNext;                  // 0x08
    void* (*pfnGet)();                      // 0x10
};

// 0x0000000140548DC0
Link_140548DC0* sub_0000000140548DC0(Key_140548DC0* pKey, Tree_140548DC0* pTree)
{
    for (Link_140548DC0* pLink = pTree->pLinks; pLink; pLink = pLink->pNext)
    {
        Key_140548DC0* pTarget = (Key_140548DC0*)pLink->pfnGet();
        if (pTarget->nId == pKey->nId)
            return pLink;
    }
    for (Link_140548DC0* pLink = pTree->pChildren; pLink; pLink = pLink->pNext)
    {
        Link_140548DC0* pFound = sub_0000000140548DC0(pKey, (Tree_140548DC0*)pLink->pfnGet());
        if (pFound)
            return pFound;
    }
    return nullptr;
}
