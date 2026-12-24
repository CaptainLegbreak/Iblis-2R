struct Info_140548C50;

struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
};

struct Info_140548C50
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_140548C50* pChildren;                  // 0x68
};

// 0x0000000140548C50
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo)
{
    for (Link_140548C50* pLink = pInfo->pChildren; pLink; pLink = pLink->pNext)
    {
        Info_140548C50* pChild = pLink->pfnGetInfo();
        if (pChild->nId == pTarget->nId)
            return pLink;
    }
    for (Link_140548C50* pLink = pInfo->pChildren; pLink; pLink = pLink->pNext)
    {
        Link_140548C50* pFound = sub_0000000140548C50(pTarget, pLink->pfnGetInfo());
        if (pFound)
            return pFound;
    }
    return 0;
}
