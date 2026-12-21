typedef unsigned char uint8_t;

struct Record_14006CAE0;
Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0

struct MonStats_1404B7CA0
{
    char unk0x00[0x3E];
    uint8_t nFlags3E;                       // 0x3E, bit 0 checked here
};

struct AiOrder_1404B7CA0
{
    int nArg;                               // +0x00
    int nMode;                              // +0x04
};

struct MonsterData_1404B7CA0
{
    char unk0x00[0x48];
    AiOrder_1404B7CA0 tOrder;               // 0x48
};

struct Unit_1404B7CA0
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    char unk0x08[0x08];
    MonsterData_1404B7CA0* pMonsterData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    uint8_t nVersion;                       // 0x1BD
};

struct Command_1404B7CA0
{
    int nType;                              // 0x00
    int pad04;
    int nArg;                               // 0x08
};

inline MonsterData_1404B7CA0* GetMonsterData_1404B7CA0(Unit_1404B7CA0* pUnit)
{
    if (pUnit && pUnit->nUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}

inline int HasFlag_1404B7CA0(Unit_1404B7CA0* pUnit)
{
    if (!pUnit || pUnit->nUnitType != 1)
        return 0;
    MonStats_1404B7CA0* pStats = (MonStats_1404B7CA0*)sub_000000014006CAE0(pUnit->nVersion, pUnit->nClassId);
    if (!pStats)
        return 0;
    return pStats->nFlags3E & 1;
}

// Clears the monster's AI order, then sets it from the command (type 0 gives mode 1, type 1 gives mode 2) when the
// monster's stats allow it. Returns false when a command could not be applied.
// 0x00000001404B7CA0
bool sub_00000001404B7CA0(Unit_1404B7CA0* pUnit, Command_1404B7CA0* pCommand)
{
    if (MonsterData_1404B7CA0* pMonsterData = GetMonsterData_1404B7CA0(pUnit))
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
        if (HasFlag_1404B7CA0(pUnit))
        {
            if (MonsterData_1404B7CA0* pMonsterData = GetMonsterData_1404B7CA0(pUnit))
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
        if (HasFlag_1404B7CA0(pUnit))
        {
            if (MonsterData_1404B7CA0* pMonsterData = GetMonsterData_1404B7CA0(pUnit))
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
