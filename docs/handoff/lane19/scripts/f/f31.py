import sys; sys.path.insert(0,'/home/claude/s')
_c31=sys.argv; sys.argv=['f30.py','NONE']
exec(open('/home/claude/s/f/f30.py').read())
sys.argv=_c31; W=sys.argv[1:]
ROOM='''struct D2SeedStrc;
struct D2DrlgCoordStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileXPos;                          // 0x10
    int nTileYPos;                          // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct D2RoomSeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x80];
    D2DrlgCoordStrc tCoords;                // 0x80
    D2RoomSeedStrc tSeed;                   // 0xA0
};
'''
_l=dict(g='    t.pGame = pGame;',r='    t.pRoom = pRoom;',p='    t.p10 = nullptr;',i='    t.n18 = nMonsterId;',m='    t.n1C = nMode;',z='    t.n20 = 0;',x='    t.nX = nX;',y='    t.nY = nY;',c='    t.n2C = n2C;',f='    t.n30 = nFlags;',e='    t.p38 = nullptr;')
SAS=['ezcimrgpfxy','gripmzxycfe','ezimrgcpfxy','grpimzxycfe','igemzrcpfxy','girpmzxycfe']
SAA=['\n'.join(_l[c] for c in o) for o in SAS]
INV='''struct D2DataTablesStrc
{
    char unk0x000[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int SKILLDESC_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
@VB@
}
@I2@ sub_00000001402991F0(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int nMonsterId);   // 0x00000001402991F0
struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    unsigned int n20;                       // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    void* p38;                              // 0x38
};
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
@FS@ D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_140430680 t;
@SA@
    return (D2UnitStrc*)Spawn(&t);
}
inline unsigned int ROOM_RollRandomNumber(D2RoomSeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
@SS@
    return (unsigned int)nSeed;
}
inline @LT@ ROOM_RollLimitedRandomNumber(D2RoomSeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return ROOM_RollRandomNumber(pSeed) % (unsigned int)nMax;
    return ROOM_RollRandomNumber(pSeed) & (nMax - 1);
}
@CO@
@FS@ int MONSTERREGION_FindSpawnLocation(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nMonsterId, int* pX, int* pY)
{
@BD@
    return 0;
}
'''
CO=['''inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordStrc* pCoords)
{
    if (pRoom)
        *pCoords = pRoom->tCoords;
    else
        *pCoords = D2DrlgCoordStrc();
}
inline D2RoomSeedStrc* DUNGEON_GetRoomSeed(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return nullptr;
    return &pRoom->tSeed;
}''','''inline D2DrlgCoordStrc DUNGEON_GetRoomCoords(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return D2DrlgCoordStrc();
    return pRoom->tCoords;
}
inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordStrc* pCoords)
{
    *pCoords = DUNGEON_GetRoomCoords(pRoom);
}
inline D2RoomSeedStrc* DUNGEON_GetRoomSeed(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return nullptr;
    return &pRoom->tSeed;
}''']
CO.append(CO[1].replace('''    if (!pRoom)
        return D2DrlgCoordStrc();
    return pRoom->tCoords;''','''    D2DrlgCoordStrc tCoords = {};
    if (pRoom)
        tCoords = pRoom->tCoords;
    return tCoords;'''))
BD=['''    D2DrlgCoordStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    D2RoomSeedStrc* pSeed = DUNGEON_GetRoomSeed(pRoom);
    const int nBaseX = tCoords.nSubtileX + 1;
    const int nBaseY = tCoords.nSubtileY + 1;
    const int nWidth = tCoords.nSubtileWidth - 1;
    const int nHeight = tCoords.nSubtileHeight - 1;
    for (int i = 0; i < 20; ++i)
    {
        const int nX = nBaseX + ROOM_RollLimitedRandomNumber(pSeed, nWidth);
        const int nY = nBaseY + ROOM_RollLimitedRandomNumber(pSeed, nHeight);
        if (D2GAME_SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, 1, -1, 1))
        {
            *pX = nX;
            *pY = nY;
            return 1;
        }
    }''','''    D2RoomSeedStrc* pSeed = DUNGEON_GetRoomSeed(pRoom);
    D2DrlgCoordStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    ++tCoords.nSubtileX;
    ++tCoords.nSubtileY;
    --tCoords.nSubtileWidth;
    --tCoords.nSubtileHeight;
    for (int i = 0; i < 20; ++i)
    {
        const int nX = tCoords.nSubtileX + ROOM_RollLimitedRandomNumber(pSeed, tCoords.nSubtileWidth);
        const int nY = tCoords.nSubtileY + ROOM_RollLimitedRandomNumber(pSeed, tCoords.nSubtileHeight);
        if (D2GAME_SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, 1, -1, 1))
        {
            *pX = nX;
            *pY = nY;
            return 1;
        }
    }''']
VBI=['''    return nMonsterId >= DATATBLS_GetTables(nVersion)->nMonStatsTxtRecordCount ? -1 : nMonsterId;''','''    const int nRecords = DATATBLS_GetTables(nVersion)->nMonStatsTxtRecordCount;
    return nRecords <= nMonsterId ? -1 : nMonsterId;''']
if W and W[0]=='1404A9DF0':
    Q['room']=Q['room'].replace('struct D2ActiveRoomStrc;\n',ROOM.replace('struct D2SeedStrc;\n','')) if 'tCoords' not in Q['room'] else Q['room']
    FN('1404A9DF0','AITHINK_Fn082_InvisoSpawner: while a player is near, lets one monster at a time into its room until its number is spent, then is gone.',['KMDN','KMND','DKMN','MKDN'],'''
    if (!pAiControl->dwAiParam[0])
        pAiControl->dwAiParam[1] = PARAM(0);
    if (nDistance <= PARAM(1))
    {
        if (pAiControl->dwAiParam[1] <= 0)
        {
            AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
            return;
        }
        if (pAiControl->dwAiParam[0] <= pGame->frame)
        {
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
            const int nMonsterId = sub_00000001402991F0(pGame->nVersion, pRoom, SKILLDESC_ValidateMonsterId(pGame->nVersion, 96));
            int nX;
            int nY;
            if (MONSTERREGION_FindSpawnLocation(pGame, pRoom, nMonsterId, &nX, &nY) && D2GAME_SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, 1, 2, 0x42))
            {
                --pAiControl->dwAiParam[1];
                pAiControl->dwAiParam[0] = pGame->frame + PARAM(2);
            }
        }
    }
    IDLE(15);
''',extra=INV,axes=dict(SA=SAA,CO=CO,BD=BD,VB=VBI,I2=['int','short'],FS=['__forceinline','inline'],LT=['unsigned int','int'],SS=['    pSeed->nLowSeed = (unsigned int)nSeed;\n    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);','    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);\n    pSeed->nLowSeed = (unsigned int)nSeed;']),needs='room attackxy game',limit=1200)
