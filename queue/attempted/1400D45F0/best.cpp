struct Unit
{
    int dwUnitType;                         // 0x000
    int nClassId;                           // 0x004
    int id;                                 // 0x008
};
struct Slot_1400D45F0
{
    char pad00[0x8C];
    int nSkillId;                           // 0x8C, at +0xD4C of the first one
    char pad90[0x24];
    int nMode;                              // 0xB4, at +0xD74 of the first one
};
struct Registry_1400BD800
{
    char pad000[0xCC0];
    Slot_1400D45F0 aSlots[8];               // 0xCC0
};
struct Target_1400D45F0
{
    int nUnitId;                            // 0x00
    int nUnitType;                          // 0x04
    float fScore;                           // 0x08
};
struct Controller_1400D45F0
{
    Target_1400D45F0 aTargets[1];           // 0x00
};
struct Entry_1400D4A90;
struct D2UnitStrc;
struct UnitHashTable_140067470
{
    Unit* aBuckets[128];                    // 0x000
};
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
float sub_00000001400D4B00(void* pOwner, Entry_1400D4A90* pEntry, void* pTarget, int nId);   // 0x00000001400D4B00
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
float sub_00000001400D4510(void* pOwner, Unit* pPlayer, Unit* pTarget, int nSkillId);   // 0x00000001400D4510
int sub_00000001400D4EB0(void* pArg, Unit* pUnit, void* pContext);   // 0x00000001400D4EB0
int sub_000000014023D600(D2UnitStrc* pUnit, D2UnitStrc* pObject);   // 0x000000014023D600
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
bool sub_00000001400D4780(void* pOwner, Unit* pPlayer, Unit* pTarget, Unit* pOther);   // 0x00000001400D4780

inline unsigned int GetPlayerSlot(const Unit* pPlayer)
{
    if (pPlayer && pPlayer->dwUnitType == 0)
    {
        const int nId = pPlayer->id;
        for (unsigned int i = 0; i < 8; ++i)
        {
            if (g_0000000141C79000[i] == nId)
                return i;
        }
    }
    return -1;
}
inline int GetClass(const Unit* pUnit) { int n = -1; if (pUnit) n = pUnit->nClassId; return n; }
inline int GetId(const Unit* pUnit) { return pUnit ? pUnit->id : -1; }
inline Unit* FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

// Rates a unit as a target for the controller, keeps it when it is the best one of its kind, and tells whether it beats the current one.
// 0x00000001400D45F0
bool sub_00000001400D45F0(Controller_1400D45F0* pController, Unit* pPlayer, Unit* pTarget, Unit* pCurrent)
{
    float fScore = sub_00000001400D4B00(pController, reinterpret_cast<Entry_1400D4A90*>(pPlayer), pTarget, 8);
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    const unsigned int nSlot = GetPlayerSlot(pPlayer);
    if (pRegistry->aSlots[nSlot].nMode == 3)
    {
        fScore = sub_00000001400D4B00(pController, reinterpret_cast<Entry_1400D4A90*>(pPlayer), pTarget, GetClass(pPlayer));
        const int nSkillId = pRegistry->aSlots[nSlot].nSkillId;
        if (fScore == -1.0f && nSkillId != -1)
            fScore = sub_00000001400D4510(pController, pPlayer, pTarget, nSkillId);
    }
    const int nType = sub_00000001400D4EB0(pController, pPlayer, pTarget);
    if (fScore != -1.0f && (nType != 2 || sub_000000014023D600(reinterpret_cast<D2UnitStrc*>(pPlayer), reinterpret_cast<D2UnitStrc*>(pTarget))))
    {
        Unit* pBest = FindUnit(pController->aTargets[nType].nUnitId, pController->aTargets[nType].nUnitType);
        if (!pBest || sub_00000001400D4780(pController, pPlayer, pTarget, pBest))
        {
            pController->aTargets[nType].nUnitId = GetId(pTarget);
            pController->aTargets[nType].nUnitType = pTarget->dwUnitType;
            pController->aTargets[nType].fScore = fScore;
        }
    }
    return sub_00000001400D4780(pController, pPlayer, pTarget, pCurrent);
}
