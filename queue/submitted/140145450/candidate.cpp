struct Unit;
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
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
void sub_00000001401453F0();   // 0x00000001401453F0
// iblis: differs the callee never reads its argument and this caller gives none
void sub_000000014014DB10(int nUnitId);   // 0x000000014014DB10
void sub_00000001400909B0(int nPanel, int nMode);   // 0x00000001400909B0
bool sub_0000000140145540();   // 0x0000000140145540
// iblis: differs this caller returns the callee's result and gives it nothing to read

// Goes on with the talk while its NPC is there, else closes the talk and its panel.
// 0x0000000140145450
bool sub_0000000140145450()
{
    if (g_0000000141DEBCF0 && CLIENT_FindUnit(g_0000000141DEBCEC, 1))
    {
        sub_00000001401453F0();
        return sub_0000000140145540();
    }
    g_0000000141DEBC34 = 0;
    sub_000000014014DB10(g_0000000141DEBCEC);
    sub_00000001400909B0(8, 0);
    return false;
}
