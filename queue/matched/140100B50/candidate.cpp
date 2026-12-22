struct Unit
{
    unsigned char reserved[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x18 - 0x08];
    RoomData* data;                         // 0x18
};

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
void sub_00000001400E3320(unsigned char nVersion, unsigned char nResult);   // 0x00000001400E3320

// Looks up the local player's table version and the level it stands in, and passes the version and the lookup for that level on.
// 0x0000000140100B50
void sub_0000000140100B50()
{
    unsigned char nVersion;
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        if (!pPlayer)
            nVersion = 0;
        else
            nVersion = pPlayer->tableIndex;
    }
    else
    {
        nVersion = g_0000000141D67CD0;
    }
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom((D2UnitStrc*)sub_0000000140073B10(g_PlayerIndex));
    int nLevelId;
    if (!pRoom)
        nLevelId = 0;
    else
        nLevelId = pRoom->data->level->id;
    sub_00000001400E3320(nVersion, DATATBLS_GetActFromLevel(nVersion, nLevelId));
}
