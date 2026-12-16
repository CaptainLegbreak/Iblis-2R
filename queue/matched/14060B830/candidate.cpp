// Finds the link whose target has pKey's id: first among the tree's own links at +0x70, then recursively under each
// child link at +0x68.
struct Key_14060B830
{
    int n00;
    int nId;                                // 0x04
};

struct Link_14060B830;
struct Tree_14060B830
{
    char unk0x00[0x68];
    Link_14060B830* pChildren;              // 0x68
    Link_14060B830* pLinks;                 // 0x70
};

struct Link_14060B830
{
    void* p00;
    Link_14060B830* pNext;                  // 0x08
    void* (*pfnGet)();                      // 0x10
};

// 0x000000014060B830
Link_14060B830* sub_000000014060B830(Key_14060B830* pKey, Tree_14060B830* pTree)
{
    for (Link_14060B830* pLink = pTree->pLinks; pLink; pLink = pLink->pNext)
    {
        Key_14060B830* pTarget = (Key_14060B830*)pLink->pfnGet();
        if (pTarget->nId == pKey->nId)
            return pLink;
    }
    for (Link_14060B830* pLink = pTree->pChildren; pLink; pLink = pLink->pNext)
    {
        Link_14060B830* pFound = sub_000000014060B830(pKey, (Tree_14060B830*)pLink->pfnGet());
        if (pFound)
            return pFound;
    }
    return nullptr;
}
