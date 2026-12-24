// Spawns a monster at (nX, nY) in the room, retrying with the other spawn mode and then at a free spot near it, copies
// its nine monster modifiers in and applies the four fixed ones and those nine; with bChampion it also refreshes the
// monster's state, applies the extra record's value and flags its link.
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2ActiveRoomStrc;
struct Link_1403DCA10
{
    char unk0x00[0x38];
    unsigned short wFlags;                  // 0x38
};
struct State_1403DCA10
{
    int aUnk00[3];
    int nW;                                 // 0x0C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned short wTypeFlags;              // 0x1A
    char unk0x1C[0x20 - 0x1C];
    unsigned char nMonUMods[9];             // 0x20
    char unk0x29[0x38 - 0x29];
    Link_1403DCA10* pLink;                  // 0x38
    char unk0x40[0x98 - 0x40];
    State_1403DCA10 tState;                 // 0x98
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2MonsterDataStrc* pMonsterData;        // 0x10
};
struct Extra_1403DCA10
{
    char unk0x00[0x48];
    int nValue;                             // 0x48
};
struct D2MonStatsTxt_14006CAE0
{
    char unk0x00[0x3D];
    unsigned char nFlags3D;                 // 0x3D
};
struct SpawnArgs_140430680
{
    D2GameStrc* game;                       // 0x00
    D2ActiveRoomStrc* room;                 // 0x08
    void* owner;                            // 0x10
    int id;                                 // 0x18
    int enabled;                            // 0x1C
    int zero;                               // 0x20
    int x;                                  // 0x24
    int y;                                  // 0x28
    int value;                              // 0x2C
    unsigned short flags;                   // 0x30
    unsigned short unknown;                 // 0x32
    unsigned unknown2;                      // 0x34
    Extra_1403DCA10* extra;                 // 0x38
};

D2MonStatsTxt_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
D2UnitStrc* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
int sub_000000014035FAB0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pTile, int nMonsterId, int* pX, int* pY, int nFlags);   // 0x000000014035FAB0
void sub_00000001403DDBC0(D2UnitStrc* pUnit, int nValue);   // 0x00000001403DDBC0
void sub_00000001403DDC40(D2UnitStrc* pUnit, int nValue);   // 0x00000001403DDC40
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
typedef void (*UModFn_1403DCA10)(D2UnitStrc* pUnit, unsigned char nUMod, unsigned int bArg);
extern UModFn_1403DCA10 g_00000001419F2A50[];   // 0x00000001419F2A50
extern const unsigned char g_000000014164C708[4];   // 0x000000014164C708

__forceinline D2MonsterDataStrc* GetMonsterData(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}
__forceinline D2UnitStrc* SpawnAt(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nZero, int nMode, unsigned short wFlags, Extra_1403DCA10* pExtra)
{
    SpawnArgs_140430680 tArgs;
    tArgs.game = pGame;
    tArgs.room = pRoom;
    tArgs.owner = nullptr;
    tArgs.id = nMonsterId;
    tArgs.enabled = 1;
    tArgs.zero = nZero;
    tArgs.x = nX;
    tArgs.y = nY;
    tArgs.value = nMode;
    tArgs.flags = wFlags;
    tArgs.extra = pExtra;
    return Spawn(&tArgs);
}
__forceinline void ApplyUMod(D2UnitStrc* pUnit, unsigned char nUMod, unsigned int bArg)
{
    UModFn_1403DCA10 pfn = g_00000001419F2A50[nUMod];
    if (pfn)
        pfn(pUnit, nUMod, bArg);
}
__forceinline void SetTypeFlag(D2UnitStrc* pUnit, unsigned short wFlag, bool bSet)
{
    D2MonsterDataStrc* pData = GetMonsterData(pUnit);
    if (pData)
    {
        if (bSet)
            pData->wTypeFlags |= wFlag;
        else
            pData->wTypeFlags &= ~wFlag;
    }
}

// 0x00000001403DCA10
D2UnitStrc* sub_00000001403DCA10(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nZero, Extra_1403DCA10* pExtra, bool bChampion, const unsigned char* pUMods)
{
    unsigned short wFlags = bChampion ? 0x166A : 0x662;
    D2MonStatsTxt_14006CAE0* pMonStats = sub_000000014006CAE0(pGame->nItemsTxtVersion, nMonsterId);
    if (pMonStats && (pMonStats->nFlags3D & 0x40))
        wFlags |= 0x80;

    D2UnitStrc* pUnit = SpawnAt(pGame, pRoom, nX, nY, nMonsterId, nZero, -1, wFlags, pExtra);
    if (!pUnit)
    {
        pUnit = SpawnAt(pGame, pRoom, nX, nY, nMonsterId, nZero, 4, wFlags, pExtra);
        if (!pUnit)
        {
            if (!sub_000000014035FAB0(pGame, pRoom, nullptr, nMonsterId, &nX, &nY, 1))
                return nullptr;
            pUnit = SpawnAt(pGame, pRoom, nX, nY, nMonsterId, nZero, -1, wFlags, pExtra);
            if (!pUnit)
                return nullptr;
        }
    }

    D2MonsterDataStrc* pData = GetMonsterData(pUnit);
    unsigned char* pDst = pData ? pData->nMonUMods : nullptr;
    for (int i = 0; i < 9; ++i)
        pDst[i] = pUMods[i];
    SetTypeFlag(pUnit, 0x10, true);
    SetTypeFlag(pUnit, 0x400, bChampion);

    for (int i = 0; i < 4; ++i)
        ApplyUMod(pUnit, g_000000014164C708[i], 0);
    for (int i = 0; i < 9; ++i)
        ApplyUMod(pUnit, pDst[i], 0);

    if (bChampion)
    {
        const int nValue = pExtra->nValue;
        pData = GetMonsterData(pUnit);
        if (pData)
        {
            State_1403DCA10 tState = pData->tState;
            sub_00000001403DDBC0(pUnit, tState.nW);
        }
        sub_00000001403DDC40(pUnit, nValue);
        if (pUnit->dwUnitType == 1 && STATLIST_GetUnitAlignment(pUnit) != 2)
        {
            pData = GetMonsterData(pUnit);
            if (pData && pData->pLink)
                pData->pLink->wFlags |= 8;
        }
    }
    return pUnit;
}
