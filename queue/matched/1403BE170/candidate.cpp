struct PlayerData_1403BE170
{
    char pad000[0xF0];
    void* pClient;                          // 0xF0
};

struct Unit_1403BE170
{
    int nUnitType;                          // 0x00
    unsigned int dwClassId;                 // 0x04
    int nUnitId;                            // 0x08
    char pad0C[0x04];
    PlayerData_1403BE170* pPlayerData;      // 0x10
};

void sub_00000001403BD740(void* pClient, int nUnitId, int nMessage);   // 0x00000001403BD740

static inline void* GetClient(Unit_1403BE170* pUnit)
{
    if (pUnit && pUnit->nUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// 0x00000001403BE170
void sub_00000001403BE170(void* pContext, Unit_1403BE170* pPlayer, Unit_1403BE170* pTarget)
{
    if (pPlayer == pTarget)
        return;

    int nUnitId = -1;
    if (pTarget)
        nUnitId = pTarget->nUnitId;

    sub_00000001403BD740(GetClient(pPlayer), nUnitId, 9);
}
