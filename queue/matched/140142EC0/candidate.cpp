// Iblis-Codex: UNITSND_PlayHitSound (0x004CC410, Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2StatListExStrc
{
    char pad000[0x1C];
    int dwFlags;                            // 0x01C
    char pad020[0xB30 - 0x20];
    unsigned int aStateBits[8];            // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[0x88 - 8];
    D2StatListExStrc* stats;                // 0x088
    char pad090[0xC8 - 0x90];
    unsigned int nSfxTicks;                 // 0x0C8
    char pad0CC[0x110 - 0xCC];
    int dwLastHitClass;                     // 0x110
    char pad114[0x1BD - 0x114];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char pad0000[0x2D0];
    int nStatesTxtRecordCount;              // 0x02D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
struct D2UnitSndPlayerStrc
{
    int nGetHitSound;                       // 0x00
    int nDeathSound;                        // 0x04
};
struct MonSoundsRecord
{
    char pad00[0x34];
    int nHitSound;                          // 0x34
    int nHitDelay;                          // 0x38
    int nDeathSound;                        // 0x3C
    int nDeathDelay;                        // 0x40
};
struct Settings_077F30
{
    char aPad00[0x14];
    unsigned int nTick;                     // 0x14
};
#pragma pack(push, 4)
struct SoundInstance
{
    char aPad00[0xC];
    void* hSound;                           // 0x0C
    char aPad14[0x10];
    int nVolume;                            // 0x24
};
#pragma pack(pop)

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern D2UnitSndPlayerStrc* const g_0000000141619940[8];   // 0x0000000141619940
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141D6C36C;   // 0x0000000141D6C36C
extern SoundInstance** g_0000000141E122A0;   // 0x0000000141E122A0
// iblis: differs the same object under the type this unit uses
extern unsigned long long g_0000000141E122A8;   // 0x0000000141E122A8
int sub_0000000140140E60(D2UnitStrc* pUnit);   // 0x0000000140140E60
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140140DF0(D2UnitStrc* pUnit);   // 0x0000000140140DF0
MonSoundsRecord* sub_0000000140140F20(D2UnitStrc* pUnit);   // 0x0000000140140F20
// iblis: differs the same object, seen through the types this unit names
void UNITSND_GetHitSounds(D2UnitStrc* pUnit, int nHitClass, int bParam, int* pSound1, int* pSound2);   // 0x00000001401411C0
void* sub_000000014010F530(int nSoundId, void* pUnit, unsigned int nDelay, void* p4, bool b5);   // 0x000000014010F530
// iblis: differs its result, the new sound's handle, and the delay are used here
void* sub_000000014010DA40(void* pUnit, int nUnk);   // 0x000000014010DA40
// iblis: differs the same object under the type this unit uses
void sub_0000000140142460(D2UnitStrc* pUnit);   // 0x0000000140142460
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int UNITS_GetLastHitClass(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->dwLastHitClass;
}
__forceinline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    return DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount > nState && pUnit->stats && pUnit->stats->dwFlags < 0
        && (pUnit->stats->aStateBits[nState >> 5] & (1 << (nState & 31)));
}
inline int GAME_GetTickCount()
{
    return g_0000000141E11688->nTick;
}
inline void SOUNDINST_SetVolume(void* hSound, int nVolume)
{
    for (SoundInstance** ppSound = g_0000000141E122A0; ppSound != g_0000000141E122A0 + g_0000000141E122A8; ++ppSound)
    {
        if ((*ppSound)->hSound == hSound)
        {
            (*ppSound)->nVolume = nVolume;
            break;
        }
    }
}
inline void UNITSND_WriteSoundTick(D2UnitStrc* pUnit, int nTicks)
{
    D2_ASSERT(pUnit);
    pUnit->nSfxTicks = nTicks;
}
inline D2UnitSndPlayerStrc* UNITSND_GetPlayerSoundRecord(unsigned int nClassId)
{
    D2_ASSERT(nClassId < 8);
    return g_0000000141619940[nClassId];
}

// Plays the sounds of a blow a unit took (or died of), then its cry.
// 0x0000000140142EC0
void UNITSND_PlayHitSound(D2UnitStrc* pUnit, int nMode)
{
    const int nType = sub_0000000140140E60(pUnit);
    const int nHitClass = UNITS_GetLastHitClass(pUnit);
    if (nType == 1 && STATES_CheckState(pUnit, 0x92))
        return;

    int nSound1;
    int nSound2;
    UNITSND_GetHitSounds(pUnit, nHitClass, nMode, &nSound1, &nSound2);
    void* const hSound = sub_000000014010F530(nSound1, pUnit, 0, nullptr, false);
    sub_000000014010F530(nSound2, pUnit, 0, nullptr, false);
    if (hSound && pUnit == sub_0000000140073B10(g_PlayerIndex))
        SOUNDINST_SetVolume(hSound, 0xFF);

    if (nType == 1 && !nMode)
        sub_0000000140142460(pUnit);

    if (STATES_CheckState(pUnit, 1))
        return;
    if ((nHitClass & 0xF0) == 0xA0)
        return;

    if (nType == 1)
    {
        MonSoundsRecord* pMonSoundsTxtRecord = sub_0000000140140F20(pUnit);
        if (pMonSoundsTxtRecord)
        {
            int nSound;
            int nDelay;
            if (nMode == 3 || nMode == 0xD)
            {
                if (sub_000000014010DA40(pUnit, 0))
                    goto done;
                nSound = pMonSoundsTxtRecord->nHitSound;
                nDelay = pMonSoundsTxtRecord->nHitDelay;
            }
            else
            {
                nSound = pMonSoundsTxtRecord->nDeathSound;
                nDelay = pMonSoundsTxtRecord->nDeathDelay;
            }

            if (nSound)
                sub_000000014010F530(nSound, pUnit, nDelay, nullptr, false);
            if (nSound == 0x2E9)
            {
                sub_000000014010F530(nSound + 1, pUnit, 0, nullptr, false);
                sub_000000014010F530(nSound + 2, pUnit, 0, nullptr, false);
            }
        }
    }
    else if (nType == 0)
    {
        D2UnitSndPlayerStrc* pRecord = UNITSND_GetPlayerSoundRecord(sub_0000000140140DF0(pUnit));
        if (pRecord)
        {
            int nSound;
            int nDelay;
            if (nMode == 4 || nMode == 0x13)
            {
                if (sub_000000014010DA40(pUnit, 0))
                    goto done;
                nSound = pRecord->nGetHitSound;
                nDelay = 2;
            }
            else
            {
                nDelay = 1;
                nSound = pRecord->nDeathSound;
            }

            if (nSound)
                sub_000000014010F530(nSound, pUnit, nDelay, nullptr, false);
        }
    }

done:
    UNITSND_WriteSoundTick(pUnit, GAME_GetTickCount());
    g_0000000141D6C36C = GAME_GetTickCount();
}
