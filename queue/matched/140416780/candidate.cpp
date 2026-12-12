struct PlayerData_140416780
{
    char pad000[0xF0];
    void* pClient;                          // 0xF0
};

struct Unit_140416780
{
    int nUnitType;                          // 0x00
    unsigned int dwClassId;                 // 0x04
    int nUnitId;                            // 0x08
    char pad0C[0x04];
    PlayerData_140416780* pPlayerData;      // 0x10
};

void sub_0000000140415D50(void* pClient, int nUnitId, int nMessage);   // 0x0000000140415D50

static inline void* GetClient(Unit_140416780* pUnit)
{
    if (pUnit && pUnit->nUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// 0x0000000140416780
void sub_0000000140416780(void* pContext, Unit_140416780* pPlayer, Unit_140416780* pTarget)
{
    if (pPlayer == pTarget)
        return;

    int nUnitId = -1;
    if (pTarget)
        nUnitId = pTarget->nUnitId;

    sub_0000000140415D50(GetClient(pPlayer), nUnitId, 9);
}
