#include "D2Assert.h"

// UNITSND_CheckLevelSpeech (1.14d 0x004CC270 in Source/D2Client/UNIT/UnitSnd.cpp, body from Iblis-Codex), D2R form:
// when the player enters a level for the first time, plays the player's speech for it, unless a speech plays already.

struct Level_140144680
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_140144680
{
    char p00[0x90];
    Level_140144680* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    RoomEx_140144680* pRoomEx;              // 0x18
};
struct Player_140144680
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
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2LevelSpeechStrc
{
    int nLevels[10];                        // 0x00
    int nCondition;                         // 0x28
    unsigned short nSpeech;                 // 0x2C
};
extern D2LevelSpeechStrc* const g_0000000141619880[15];   // 0x0000000141619880
extern int g_0000000141F68540;   // 0x0000000141F68540
extern int g_0000000141D6C4A0[1024];   // 0x0000000141D6C4A0

struct Settings_077F30
{
    char pad0[0x14];
    unsigned int nTicks;                    // 0x14
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0xAF];
    unsigned char nFlags;                   // 0xAF
    char unk0xB0[0xBB - 0xB0];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)
struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A

#pragma pack(push, 4)
struct Entry_140610610
{
    int n00;                                    // 0x00
    int nRecord;                                // 0x04
    int n08;                                    // 0x08
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)
extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Player_140144680* sub_0000000140073B10(int nId);   // 0x0000000140073B10
D2ActiveRoomStrc* UNITS_GetRoom(Player_140144680* pUnit);   // 0x000000014027EBF0
bool sub_0000000140184B00(int nSlot);   // 0x0000000140184B00
void sub_0000000140143630(Player_140144680* pPlayer, int nSpeech);   // 0x0000000140143630

inline Record_1400AB780* GetRecord(DataTables_1400AB780* pTables, int nIndex)
{
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_1400AB780* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141D6826A))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

inline bool SOUNDINST_IsSpeechPlaying()
{
    Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
    for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
        if (pEntry->nState == 2)
            continue;
        Record_1400AB780* pRecord = GetRecord(g_0000000141E14C70, pEntry->nRecord);
        if (pRecord && (pRecord->nFlags & 2))
            return true;
    }
    return false;
}

inline unsigned char UNITS_GetDataSet(Player_140144680* pUnit)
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

// 0x0000000140144680
void UNITSND_CheckLevelSpeech()
{
    Player_140144680* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return;

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (nLevelId >= GetTables(UNITS_GetDataSet(pPlayer))->nLevelsCount || nLevelId == g_0000000141F68540)
        return;

    g_0000000141F68540 = nLevelId;
    if (g_0000000141D6C4A0[nLevelId])
        return;

    D2LevelSpeechStrc* pEntry;
    for (unsigned int i = 0; i < 15; ++i)
    {
        pEntry = g_0000000141619880[i];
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
        g_0000000141D6C4A0[nLevel] = 1;
    }

    if (pEntry->nCondition && !sub_0000000140184B00(pEntry->nCondition))
        return;

    if (g_0000000141E11688->nTicks - pPlayer->dwSfxTicks <= 0x3E)
        return;

    if (SOUNDINST_IsSpeechPlaying())
        return;

    sub_0000000140143630(pPlayer, pEntry->nSpeech);
}
