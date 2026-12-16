struct Info_1405EDE80;

struct Link_1405EDE80
{
    void* pUnk00;                               // 0x00
    Link_1405EDE80* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
};

struct Info_1405EDE80
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_1405EDE80* pChildren;                  // 0x68
};

// 0x00000001405EDE80
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo)
{
    for (Link_1405EDE80* pLink = pInfo->pChildren; pLink; pLink = pLink->pNext)
    {
        Info_1405EDE80* pChild = pLink->pfnGetInfo();
        if (pChild->nId == pTarget->nId)
            return pLink;
    }
    for (Link_1405EDE80* pLink = pInfo->pChildren; pLink; pLink = pLink->pNext)
    {
        Link_1405EDE80* pFound = sub_00000001405EDE80(pTarget, pLink->pfnGetInfo());
        if (pFound)
            return pFound;
    }
    return 0;
}
