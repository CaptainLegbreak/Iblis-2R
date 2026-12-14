struct Unit;

void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0

struct Link_14032D3C0;

struct LinkHolder_14032D3C0
{
    char aUnknown00[0x10];
    Link_14032D3C0* pNext;      // 0x10
};

struct LinkOwner_14032D3C0
{
    char aUnknown000[0xA0];
    LinkHolder_14032D3C0 tHolder;   // 0xA0
};

struct Link_14032D3C0
{
    int nType;                     // 0x00
    char aUnknown04[0x0C];
    LinkOwner_14032D3C0* pOwner;   // 0x10
};

struct PlayerData_14032D3C0
{
    unsigned int dwMagic;          // 0x00
    char aUnknown04[0x0C];
    Link_14032D3C0* pFirst;        // 0x10
    char aUnknown18[0x28];
    void* pCurrent;                // 0x40
};

inline int CountMatches_14032D3C0(PlayerData_14032D3C0* pData, void* pTarget)
{
    int nFound = 0;
    if (pData->dwMagic != 0x1020304)
        return 0;
    if (pTarget == pData->pCurrent)
        ++nFound;
    Link_14032D3C0* pLink = pData->pFirst;
    while (pLink)
    {
        if (pLink->nType != 4)
            break;
        if (pTarget == pLink)
            ++nFound;
        LinkOwner_14032D3C0* pOwner = pLink->pOwner;
        if (!pOwner)
            break;
        LinkHolder_14032D3C0* pHolder = &pOwner->tHolder;
        if (!pHolder)
            break;
        pLink = pHolder->pNext;
    }
    return nFound;
}

// Whether pTarget is the player data's current entry or one of the type-4 links in its chain.
// 0x000000014032D3C0
int sub_000000014032D3C0(Unit* pUnit, void* pTarget, PlayerData_14032D3C0* pData)
{
    int bResult = 0;
    if (!pData)
        pData = (PlayerData_14032D3C0*)GetPlayerData(pUnit);
    int nFound = (pData && pTarget) ? CountMatches_14032D3C0(pData, pTarget) : 0;
    bResult = nFound != 0;
    return bResult;
}
