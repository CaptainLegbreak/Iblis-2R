#include "D2Assert.h"

// UNITSND_CheckLevelSpeech (1.14d 0x004CC270 in Source/D2Client/UNIT/UnitSnd.cpp, body from Iblis-Codex), D2R form:
// when the player enters a level for the first time, plays the player's speech for it, unless a speech plays already.

struct Level_14011F280
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_14011F280
{
    char p00[0x90];
    Level_14011F280* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    RoomEx_14011F280* pRoomEx;              // 0x18
};
struct Player_14011F280
{
    char p000[0xC8];
    unsigned int dwSfxTicks;                // 0x0C8
    char p0CC[0xF1];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p0000[0x1488];
    int nLevelsCount;                       // 0x1488
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2LevelSpeechStrc
{
    int nLevels[10];                        // 0x00
    int nCondition;                         // 0x28
    unsigned short nSpeech;                 // 0x2C
};
extern D2LevelSpeechStrc* const g_000000014156BA10[15];   // 0x000000014156BA10
extern int g_0000000141E792C8;   // 0x0000000141E792C8
extern int g_0000000141C7D290[1024];   // 0x0000000141C7D290

struct Settings_077F30
{
    char pad0[0x14];
    unsigned int nTicks;                    // 0x14
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0xAF];
    unsigned char nFlags;                   // 0xAF
    char unk0xB0[0xBB - 0xB0];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)
struct DataTables_14009AA00
{
    char unk0x00[0x518];
    Record_14009AA00* pRecords;             // 0x518
    int nRecords;                           // 0x520
};
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046

#pragma pack(push, 4)
struct Entry_1405A1630
{
    int n00;                                    // 0x00
    int nRecord;                                // 0x04
    int n08;                                    // 0x08
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)
extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068

extern int g_PlayerIndex;   // 0x0000000141DD2314
Player_14011F280* sub_000000014006B290(int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(Player_14011F280* pUnit);   // 0x0000000140237CA0
bool sub_0000000140150170(int nSlot);   // 0x0000000140150170
void sub_000000014011E210(Player_14011F280* pPlayer, int nSpeech);   // 0x000000014011E210

inline Record_14009AA00* GetRecord(DataTables_14009AA00* pTables, int nIndex)
{
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_14009AA00* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141C79046))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

inline bool SOUNDINST_IsSpeechPlaying()
{
    Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
    for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        if (pEntry->nState == 2)
            continue;
        Record_14009AA00* pRecord = GetRecord(g_0000000141D259F0, pEntry->nRecord);
        if (pRecord && (pRecord->nFlags & 2))
            return true;
    }
    return false;
}

inline unsigned char UNITS_GetDataSet(Player_14011F280* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom->pRoomEx->pLevel->nLevelId;
}

inline bool UNITSND_HasSlotValue(const int* pLevels, int nLevelId)
{
    for (int i = 0; i < 10; ++i)
    {
        if (!pLevels[i])
            return false;
        if (pLevels[i] == nLevelId)
            return true;
    }
    return false;
}

// 0x000000014011F280
void UNITSND_CheckLevelSpeech()
{
    Player_14011F280* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return;

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (nLevelId >= GetTables(UNITS_GetDataSet(pPlayer))->nLevelsCount || nLevelId == g_0000000141E792C8)
        return;

    g_0000000141E792C8 = nLevelId;
    if (g_0000000141C7D290[nLevelId])
        return;

    D2LevelSpeechStrc* pEntry;
    for (unsigned int i = 0; i < 15; ++i)
    {
        pEntry = g_000000014156BA10[i];
        if (!pEntry)
            return;
        if (UNITSND_HasSlotValue(pEntry->nLevels, nLevelId))
            goto found;
    }
    return;

found:
    const int* pLevel = pEntry->nLevels;
    for (int j = 0; j < 10; ++j, ++pLevel)
    {
        const int nLevel = *pLevel;
        if (!nLevel)
            break;
        g_0000000141C7D290[nLevel] = 1;
    }

    if (pEntry->nCondition && !sub_0000000140150170(pEntry->nCondition))
        return;

    if (g_0000000141D22448->nTicks - pPlayer->dwSfxTicks <= 0x3E)
        return;

    if (SOUNDINST_IsSpeechPlaying())
        return;

    sub_000000014011E210(pPlayer, pEntry->nSpeech);
}
