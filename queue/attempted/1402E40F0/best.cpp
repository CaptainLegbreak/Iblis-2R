struct Unit;

void* GetPlayerData(Unit* pUnit);   // 0x0000000140236970

struct Link_1402E40F0;

struct LinkHolder_1402E40F0
{
    char aUnknown00[0x10];
    Link_1402E40F0* pNext;      // 0x10
};

struct LinkOwner_1402E40F0
{
    char aUnknown000[0xA0];
    LinkHolder_1402E40F0 tHolder;   // 0xA0
};

struct Link_1402E40F0
{
    int nType;                     // 0x00
    char aUnknown04[0x0C];
    LinkOwner_1402E40F0* pOwner;   // 0x10
};

struct PlayerData_1402E40F0
{
    unsigned int dwMagic;          // 0x00
    char aUnknown04[0x0C];
    Link_1402E40F0* pFirst;        // 0x10
    char aUnknown18[0x28];
    void* pCurrent;                // 0x40
};

inline int CountMatches_1402E40F0(PlayerData_1402E40F0* pData, void* pTarget)
{
    int nFound = 0;
    if (pData->dwMagic != 0x1020304)
        return 0;
    if (pTarget == pData->pCurrent)
        ++nFound;
    Link_1402E40F0* pLink = pData->pFirst;
    while (pLink)
    {
        if (pLink->nType != 4)
            break;
        if (pTarget == pLink)
            ++nFound;
        LinkOwner_1402E40F0* pOwner = pLink->pOwner;
        if (!pOwner)
            break;
        LinkHolder_1402E40F0* pHolder = &pOwner->tHolder;
        if (!pHolder)
            break;
        pLink = pHolder->pNext;
    }
    return nFound;
}

// Whether pTarget is the player data's current entry or one of the type-4 links in its chain.
// 0x00000001402E40F0
int sub_00000001402E40F0(Unit* pUnit, void* pTarget, PlayerData_1402E40F0* pData)
{
    int bResult = 0;
    if (!pData)
        pData = (PlayerData_1402E40F0*)GetPlayerData(pUnit);
    int nFound = (pData && pTarget) ? CountMatches_1402E40F0(pData, pTarget) : 0;
    bResult = nFound != 0;
    return bResult;
}
