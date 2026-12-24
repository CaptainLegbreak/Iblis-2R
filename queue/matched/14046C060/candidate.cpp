typedef unsigned char uint8_t;

struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0

struct MonStats_14046C060
{
    char unk0x00[0x3E];
    uint8_t nFlags3E;                       // 0x3E, bit 0 checked here
};

struct AiOrder_14046C060
{
    int nArg;                               // +0x00
    int nMode;                              // +0x04
};

struct MonsterData_14046C060
{
    char unk0x00[0x40];
    AiOrder_14046C060 tOrder;               // 0x48
};

struct Unit_14046C060
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    char unk0x08[0x08];
    MonsterData_14046C060* pMonsterData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    uint8_t nVersion;                       // 0x1BD
};

struct Command_14046C060
{
    int nType;                              // 0x00
    int pad04;
    int nArg;                               // 0x08
};

inline MonsterData_14046C060* GetMonsterData_14046C060(Unit_14046C060* pUnit)
{
    if (pUnit && pUnit->nUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}

inline int HasFlag_14046C060(Unit_14046C060* pUnit)
{
    if (!pUnit || pUnit->nUnitType != 1)
        return 0;
    MonStats_14046C060* pStats = (MonStats_14046C060*)sub_00000001400670E0(pUnit->nVersion, pUnit->nClassId);
    if (!pStats)
        return 0;
    return pStats->nFlags3E & 1;
}

// Clears the monster's AI order, then sets it from the command (type 0 gives mode 1, type 1 gives mode 2) when the
// monster's stats allow it. Returns false when a command could not be applied.
// 0x000000014046C060
bool sub_000000014046C060(Unit_14046C060* pUnit, Command_14046C060* pCommand)
{
    if (MonsterData_14046C060* pMonsterData = GetMonsterData_14046C060(pUnit))
    {
        pMonsterData->tOrder.nArg = 0;
        pMonsterData->tOrder.nMode = 0;
    }
    if (!pCommand)
        return true;
    switch (pCommand->nType)
    {
    case 0:
    {
        int nArg = pCommand->nArg;
        if (HasFlag_14046C060(pUnit))
        {
            if (MonsterData_14046C060* pMonsterData = GetMonsterData_14046C060(pUnit))
            {
                pMonsterData->tOrder.nArg = nArg;
                pMonsterData->tOrder.nMode = 1;
                return true;
            }
        }
        break;
    }
    case 1:
    {
        int nArg = pCommand->nArg;
        if (HasFlag_14046C060(pUnit))
        {
            if (MonsterData_14046C060* pMonsterData = GetMonsterData_14046C060(pUnit))
            {
                pMonsterData->tOrder.nArg = nArg;
                pMonsterData->tOrder.nMode = 2;
                return true;
            }
        }
        break;
    }
    }
    return false;
}
