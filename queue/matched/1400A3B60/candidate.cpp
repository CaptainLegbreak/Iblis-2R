struct Unit
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
extern int* g_0000000141DE1188;   // 0x0000000141DE1188
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct Level_1400A3B60
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct Drlg_1400A3B60
{
    char pad000[0x90];
    Level_1400A3B60* pLevel;                     // 0x90
};
struct Room_1400A3B60
{
    char pad000[0x18];
    Drlg_1400A3B60* pDrlgRoom;                   // 0x18
};
struct Record1402A06A0
{
    char pad000[0x08];
    int nLayer;                             // 0x08
};
Record1402A06A0* sub_0000000140258950(unsigned char nVersion, int nLevelId);   // 0x0000000140258950
void* sub_00000001400A3400(int nLayer);   // 0x00000001400A3400
void sub_00000001400A3880(unsigned char nVersion, Room_1400A3B60* pRoom, int nFlag, void* pLayer);   // 0x00000001400A3880
inline unsigned char GetVersion_1400A3B60()
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        return !pPlayer ? 0 : pPlayer->nItemsTxtVersion;
    }
    return g_0000000141C78ABF;
}

// Shows the room on the automap layer of its level, then goes back to the layer that was open.
// 0x00000001400A3B60
void sub_00000001400A3B60(Room_1400A3B60* pRoom)
{
    unsigned char nVersion = GetVersion_1400A3B60();
    int nLayer = g_0000000141DE1188 ? *g_0000000141DE1188 : -1;
    Record1402A06A0* pRecord = sub_0000000140258950(nVersion, !pRoom ? 0 : pRoom->pDrlgRoom->pLevel->nLevelId);
    sub_00000001400A3880(nVersion, pRoom, 1, sub_00000001400A3400(pRecord->nLayer));
    if (nLayer != -1)
        sub_00000001400A3400(nLayer);
}
