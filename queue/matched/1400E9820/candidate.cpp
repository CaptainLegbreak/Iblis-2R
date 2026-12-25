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
struct sub_000000014002F440_Element
{
    bool bEnabled;                         // 0x00
    bool bHeld;                             // 0x01
    int nUnitType;                          // 0x04
    int nUnitId;                            // 0x08
    int n0C;                                // 0x0C
};
extern sub_000000014002F440_Element g_0000000141D22FE0[];   // 0x0000000141D22FE0
int sub_000000014006BC80(Unit* pUnit, void* pA, int nB, int nC, int nD);   // 0x000000014006BC80
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0

// The unit the player has selected; one that can no longer be selected is dropped.
// 0x00000001400E9820
void* sub_00000001400E9820(unsigned int nPlayer)
{
    if (g_0000000141D22FE0[nPlayer].bEnabled)
    {
        Unit* pUnit = CLIENT_FindUnit(g_0000000141D22FE0[nPlayer].nUnitId, g_0000000141D22FE0[nPlayer].nUnitType);
        if (!pUnit || !sub_000000014006BC80(pUnit, nullptr, 0, -1, -1))
        {
            g_0000000141D22FE0[nPlayer].bHeld = false;
            sub_00000001400E98D0(nPlayer);
            return nullptr;
        }
        return pUnit;
    }
    return nullptr;
}
