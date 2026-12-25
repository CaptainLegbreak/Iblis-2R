struct Unit
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct D2QuestRecordStrc;
extern D2QuestRecordStrc* g_0000000141DEBD08;   // 0x0000000141DEBD08
extern unsigned char g_0000000141C79044;   // 0x0000000141C79044
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
int ITEMS_GetAllRepairCosts(void* pGame, Unit* pPlayer, int nClassId, int nDifficulty, D2QuestRecordStrc* pRecord, void* pLast);   // 0x000000014022E2C0

inline int Rate(Unit* p, int c, int d, D2QuestRecordStrc* r) { return ITEMS_GetAllRepairCosts(nullptr, p, c, d, r, nullptr); }
// The price rate of the NPC the player is talking to, or 0.
// 0x00000001401A50D0
int sub_00000001401A50D0()
{
    Unit* pNpc = g_0000000141DEBCF0 ? CLIENT_FindUnit(g_0000000141DEBCEC, 1) : nullptr;
    if (!pNpc)
        return 0;
    return Rate(sub_000000014006B290(g_PlayerIndex), pNpc->dwClassId, g_0000000141C79044, g_0000000141DEBD08);
}
