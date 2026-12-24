struct Info_1404DA400;

struct Link_1404DA400
{
    void* pUnk00;                               // 0x00
    Link_1404DA400* pNext;                      // 0x08
    Info_1404DA400* (*pfnGetInfo)();            // 0x10
};

struct Info_1404DA400
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_1404DA400* pChildren;                  // 0x68
};

// 0x00000001404DA400
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo)
{
    for (Link_1404DA400* pLink = pInfo->pChildren; pLink; pLink = pLink->pNext)
    {
        Info_1404DA400* pChild = pLink->pfnGetInfo();
        if (pChild->nId == pTarget->nId)
            return pLink;
    }
    for (Link_1404DA400* pLink = pInfo->pChildren; pLink; pLink = pLink->pNext)
    {
        Link_1404DA400* pFound = sub_00000001404DA400(pTarget, pLink->pfnGetInfo());
        if (pFound)
            return pFound;
    }
    return 0;
}
