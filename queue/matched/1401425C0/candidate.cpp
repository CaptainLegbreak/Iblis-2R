// Iblis-Codex: UNITSND_UpdateModeSound (0x004CB460, Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2DrlgLevelStrc
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char pad00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char pad00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2ObjectsTxt
{
    char pad000[0xFA];
    unsigned char nFlagFA;                  // 0x0FA
};
struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;               // 0x00
};
struct SoundNode
{
    void* pSound;                           // 0x00
    SoundNode* pNext;                       // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[8];
    D2ObjectDataStrc* pObjectData;          // 0x010
    char pad018[0xB8 - 0x18];
    unsigned char bUnitSfx;                 // 0x0B8
    char pad0B9[3];
    int nSfxMode;                           // 0x0BC
    SoundNode* pQuestEvents;                // 0x0C0, on the client the list of the sounds the unit plays
    unsigned int nSfxTicks;                 // 0x0C8
    unsigned int nAsyncSfxTicks;            // 0x0CC
    char pad0D0[0x1BD - 0xD0];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_14006CAE0
{
    char pad00[0x32];
    short nBaseId;                          // 0x32
};
struct D2DataTablesStrc
{
    char pad0000[0xF98];
    int nMonStatsTxtRecordCount;            // 0x0F98
    char pad0F9C[0x1550 - 0xF9C];
    unsigned int nObjectsTxtRecordCount;    // 0x1550
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
struct D2UnitSndObjectStrc
{
    int nModeSound[8];                      // 0x00
    int nSoundA;                            // 0x20
    int nSoundAMode;                        // 0x24
    int nSoundB;                            // 0x28
    int nSoundBMode;                        // 0x2C
};
struct MonSoundsRecord
{
    char pad00[0x68];
    int nNeutral;                           // 0x68
    unsigned int nNeuTime;                  // 0x6C
};
#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0xB0];
    unsigned char nFlagsB0;                 // 0xB0
    char unk0xB1[0xBB - 0xB1];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
struct Entry_140610610
{
    int n00;                                // 0x00
    int nRecord;                            // 0x04
    int n08;                                // 0x08
    void* pKey;                             // 0x0C
};
#pragma pack(pop)
struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};
struct Scale_1400AC770
{
    int nPad;                               // 0x00
    float fValue;                           // 0x04
};
struct Settings_077F30
{
    char aPad00[0x14];
    unsigned int nTick;                     // 0x14
};
struct Coords_14010DCF0
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    float fZ;                               // 0x08

    Coords_14010DCF0() {}
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern D2UnitSndObjectStrc* const g_0000000141618670[];   // 0x0000000141618670
extern const int g_0000000141619908[8];   // 0x0000000141619908
extern D2UnitSndObjectStrc g_000000014198EE20;   // 0x000000014198EE20
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A
extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
static unsigned int g_0000000141D6C498;   // 0x0000000141D6C498
static unsigned int g_0000000141D6C49C;   // 0x0000000141D6C49C
extern void* g_0000000141E28F60;   // 0x0000000141E28F60

int sub_0000000140140EC0(D2UnitStrc* pUnit);   // 0x0000000140140EC0
int sub_0000000140140E60(D2UnitStrc* pUnit);   // 0x0000000140140E60
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140140DF0(D2UnitStrc* pUnit);   // 0x0000000140140DF0
MonSoundsRecord* sub_0000000140140F20(D2UnitStrc* pUnit);   // 0x0000000140140F20
// iblis: differs the same object, seen through the types this unit names
void* sub_00000001401414C0(D2UnitStrc* pUnit, int nSound);   // 0x00000001401414C0
// iblis: differs the same object, seen through the types this unit names
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
void sub_000000014010D840(void* pKey, D2UnitStrc* pUnit, int bForce);   // 0x000000014010D840
// iblis: differs the same object, seen through the types this unit names
void sub_000000014010DCF0(D2UnitStrc* pUnit, int n2, int n3, Coords_14010DCF0* pCoords);   // 0x000000014010DCF0
int sub_00000001401ABF70(int nMax);   // 0x00000001401ABF70
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline unsigned int GAME_GetTickCount()
{
    return g_0000000141E11688->nTick;
}
inline unsigned int UNITSND_ReadSoundTick(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nSfxTicks;
}
inline unsigned int UNITSND_ReadAsyncSoundTick(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nAsyncSfxTicks;
}
inline void UNITSND_WriteAsyncSoundTick(D2UnitStrc* pUnit, unsigned int nTicks)
{
    D2_ASSERT(pUnit);
    pUnit->nAsyncSfxTicks = nTicks;
}
inline int UNITSND_GetUnitSfxFlag(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->bUnitSfx;
}
inline void UNITSND_SetUnitSfx(D2UnitStrc* pUnit, unsigned char bUnitSfx)
{
    D2_ASSERT(pUnit);
    pUnit->bUnitSfx = bUnitSfx;
}
inline int UNITSND_GetSfxMode(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nSfxMode;
}
inline void UNITSND_SetSfxMode(D2UnitStrc* pUnit, int nMode)
{
    D2_ASSERT(pUnit);
    pUnit->nSfxMode = nMode;
}
inline Record_1400AB780* GetRecord(DataTables_1400AB780* pTables, int nIndex)
{
    int nRecords = pTables->nRecords;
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
inline int SOUNDHDR_GetLoopFlag(int nIndex)
{
    if (!g_0000000141E14C70->nRecords)
        return 0;
    return GetRecord(g_0000000141E14C70, nIndex)->nFlagsB0 & 0x10;
}
inline int SOUNDINST_GetSoundIdByHandle(void* pKey)
{
    for (Entry_140610610** pp = g_0000000141E122A0; pp != g_0000000141E122A0 + g_0000000141E122A8; ++pp)
    {
        if ((*pp)->pKey == pKey)
            return (*pp)->nRecord;
    }
    return 0;
}
inline void UNITSND_PurgeUnitHints(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    SoundNode* pNode = pUnit->pQuestEvents;
    while (pNode)
    {
        SoundNode* pNext = pNode->pNext;
        void* pSound = pNode->pSound;
        if (SOUNDHDR_GetLoopFlag(pSound ? SOUNDINST_GetSoundIdByHandle(pSound) : 0))
            sub_000000014010D840(pSound, pUnit, 0);
        pNode = pNext;
    }
}
inline int UNITSND_GetObjectStopSound(D2UnitStrc* pUnit, int nMode, int nOldMode)
{
    const unsigned int nClass = sub_0000000140140DF0(pUnit);
    D2_ASSERT(nClass < DATATBLS_GetDataTables(pUnit->nVersion)->nObjectsTxtRecordCount && nMode < 8);
    if (nClass >= 0x23D)
        return 0;
    D2UnitSndObjectStrc* pRecord = g_0000000141618670[nClass];
    if (!pRecord)
        return 0;
    if (pRecord == &g_000000014198EE20 && nOldMode > nMode)
        return 0;
    return pRecord->nModeSound[nMode];
}
inline int UNITSND_GetObjectModeSound(D2UnitStrc* pUnit, int nMode)
{
    const unsigned int nClass = sub_0000000140140DF0(pUnit);
    D2_ASSERT(nClass < DATATBLS_GetDataTables(pUnit->nVersion)->nObjectsTxtRecordCount && nMode < 8);
    if (nClass >= 0x23D)
        return 0;
    D2UnitSndObjectStrc* pRecord = g_0000000141618670[nClass];
    if (!pRecord)
        return 0;
    if (nClass == 0x3D)
        return g_0000000141619908[nMode];
    if (!pRecord->nSoundA && !pRecord->nSoundB)
        return 0;
    if (pRecord->nSoundAMode == nMode || pRecord->nSoundAMode == 8)
        return pRecord->nSoundA;
    if (pRecord->nSoundBMode == nMode || pRecord->nSoundBMode == 8)
        return pRecord->nSoundB;
    return 0;
}
inline int CUNIT_GetMonsterBaseId(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return -1;
    const int nClassId = pUnit->dwClassId;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nClassId);
    if (!pRecord)
        return nClassId;
    return pRecord->nBaseId;
}
inline bool MONSTERS_IsValid(int nVersion, int nId)
{
    return nId >= 0 && nId < DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;
}
inline unsigned int UNITSND_GetNeutralSound(D2UnitStrc* pUnit)
{
    MonSoundsRecord* pRecord = sub_0000000140140F20(pUnit);
    if (!pRecord)
        return 0;
    return pRecord->nNeutral;
}
inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
    {
        switch (pRoom->data->pLevel->nLevelId)
        {
        case 1:
        case 40:
        case 75:
        case 103:
        case 109:
            return 1;
        }
    }
    return 0;
}
inline float SOUND_GetRange(int nCategory)
{
    return ((Scale_1400AC770*)g_0000000141E28F60)[nCategory].fValue;
}
inline int SOUNDINST_IsNearPlayer(D2UnitStrc* pUnit)
{
    Coords_14010DCF0 tCoords;
    sub_000000014010DCF0(pUnit, 0, 0, &tCoords);
    const float fRange = SOUND_GetRange(1);
    return tCoords.fY * tCoords.fY + tCoords.fX * tCoords.fX <= fRange * fRange;
}
inline int SKILLDESC_RandomInRange(int nMin, int nMax)
{
    return nMin + sub_00000001401ABF70(nMax - nMin + 1);
}

// Plays the sound of an object's new mode (and ends its looping ones), or now and then a monster's neutral sound.
// 0x00000001401425C0
void UNITSND_UpdateModeSound(D2UnitStrc* pUnit)
{
    const int nMode = sub_0000000140140EC0(pUnit);
    if (sub_0000000140140E60(pUnit) == 2)
    {
        if (sub_0000000140140DF0(pUnit) == 0x1A && !nMode && !UNITSND_ReadAsyncSoundTick(pUnit)
            && UNITS_GetDistanceToOtherUnit(pUnit, sub_0000000140073B10(g_PlayerIndex)) < 0x14)
        {
            sub_000000014010F530(0xE57, pUnit, nullptr, nullptr, false);
            UNITSND_WriteAsyncSoundTick(pUnit, GAME_GetTickCount());
        }

        const int nSfxMode = UNITSND_GetSfxMode(pUnit);
        if (UNITSND_GetUnitSfxFlag(pUnit) && nMode == nSfxMode)
            return;
        if (pUnit->dwUnitType == 2 && pUnit->pObjectData->pObjectTxt->nFlagFA && nMode == 2 && nSfxMode == 5)
            return;

        const int nSound = UNITSND_GetObjectModeSound(pUnit, nMode);
        if (nSound)
        {
            if (!sub_00000001401414C0(pUnit, nSound))
                sub_000000014010F530(nSound, pUnit, nullptr, nullptr, false);
        }
        else
        {
            UNITSND_PurgeUnitHints(pUnit);
        }

        int bForce = 0;
        if (sub_0000000140140DF0(pUnit) == 0x3B)
            bForce = 1;

        if (UNITSND_GetUnitSfxFlag(pUnit) || bForce)
        {
            const int nStopSound = UNITSND_GetObjectStopSound(pUnit, nMode, UNITSND_GetSfxMode(pUnit));
            if (nStopSound)
                sub_000000014010F530(nStopSound, pUnit, nullptr, nullptr, false);
        }

        UNITSND_SetUnitSfx(pUnit, 1);
        UNITSND_SetSfxMode(pUnit, nMode);
        return;
    }

    if (sub_0000000140140E60(pUnit) != 1)
        return;

    int nBaseId = CUNIT_GetMonsterBaseId(pUnit);
    const short nClass = pUnit && MONSTERS_IsValid(pUnit->nVersion, nBaseId) ? nBaseId : -1;

    int bNeutral = 0;
    if (nMode == 1 || nMode == 2 || nMode == 0xF)
        bNeutral = 1;

    if (nClass == 0x6E && nMode == 8)
        bNeutral = 1;
    else if (nClass == 0x88 && nMode == 0xB)
        bNeutral = 1;

    if (!bNeutral)
        return;

    MonSoundsRecord* pMonSoundsTxtRecord = sub_0000000140140F20(pUnit);
    if (!pMonSoundsTxtRecord)
        return;

    const int nNeutral = UNITSND_GetNeutralSound(pUnit);
    const unsigned int nTick = GAME_GetTickCount();
    const unsigned int nNeuTime = pMonSoundsTxtRecord->nNeuTime;
    if (!nNeutral)
        return;
    if (sub_00000001401414C0(pUnit, nNeutral))
        return;
    if (nTick - g_0000000141D6C498 < g_0000000141D6C49C)
        return;
    if (nTick - UNITSND_ReadSoundTick(pUnit) < nNeuTime)
        return;
    if (nTick - UNITSND_ReadAsyncSoundTick(pUnit) < nNeuTime)
        return;

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (DUNGEON_IsRoomInTown(pRoom))
        return;
    if (!SOUNDINST_IsNearPlayer(pUnit))
        return;
    if (sub_00000001401ABF70(0xF))
        return;

    sub_000000014010F530(nNeutral, pUnit, nullptr, nullptr, false);
    g_0000000141D6C498 = nTick;
    UNITSND_WriteAsyncSoundTick(pUnit, nTick);
    g_0000000141D6C49C = SKILLDESC_RandomInRange(0x1E, 0x5A);
}
