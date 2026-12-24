// Iblis-Codex: UNITSND_PlayHitSound (0x004CC410, Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2StatListExStrc
{
    char pad000[0x1C];
    int dwFlags;                            // 0x01C
    char pad020[0xAF0 - 0x20];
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
    char pad0000[0x298];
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

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern D2UnitSndPlayerStrc* const g_000000014156BAD0[8];   // 0x000000014156BAD0
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141C7D280;   // 0x0000000141C7D280
extern SoundInstance** g_0000000141D23060;   // 0x0000000141D23060
// iblis: differs the same object under the type this unit uses
extern unsigned long long g_0000000141D23068;   // 0x0000000141D23068
int sub_000000014011BA40(D2UnitStrc* pUnit);   // 0x000000014011BA40
// iblis: differs the same object, seen through the types this unit names
int sub_000000014011B9D0(D2UnitStrc* pUnit);   // 0x000000014011B9D0
MonSoundsRecord* sub_000000014011BB00(D2UnitStrc* pUnit);   // 0x000000014011BB00
// iblis: differs the same object, seen through the types this unit names
void UNITSND_GetHitSounds(D2UnitStrc* pUnit, int nHitClass, int bParam, int* pSound1, int* pSound2);   // 0x000000014011BDA0
void* sub_00000001400F0180(int nSoundId, void* pUnit, unsigned int nDelay, void* p4, bool b5);   // 0x00000001400F0180
// iblis: differs its result, the new sound's handle, and the delay are used here
void* sub_00000001400EE680(void* pUnit, int nUnk);   // 0x00000001400EE680
// iblis: differs the same object under the type this unit uses
void sub_000000014011D040(D2UnitStrc* pUnit);   // 0x000000014011D040
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290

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
    return g_0000000141D22448->nTick;
}
inline void SOUNDINST_SetVolume(void* hSound, int nVolume)
{
    for (SoundInstance** ppSound = g_0000000141D23060; ppSound != g_0000000141D23060 + g_0000000141D23068; ++ppSound)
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
    return g_000000014156BAD0[nClassId];
}

// Plays the sounds of a blow a unit took (or died of), then its cry.
// 0x000000014011DAA0
void UNITSND_PlayHitSound(D2UnitStrc* pUnit, int nMode)
{
    const int nType = sub_000000014011BA40(pUnit);
    const int nHitClass = UNITS_GetLastHitClass(pUnit);
    if (nType == 1 && STATES_CheckState(pUnit, 0x92))
        return;

    int nSound1;
    int nSound2;
    UNITSND_GetHitSounds(pUnit, nHitClass, nMode, &nSound1, &nSound2);
    void* const hSound = sub_00000001400F0180(nSound1, pUnit, 0, nullptr, false);
    sub_00000001400F0180(nSound2, pUnit, 0, nullptr, false);
    if (hSound && pUnit == sub_000000014006B290(g_PlayerIndex))
        SOUNDINST_SetVolume(hSound, 0xFF);

    if (nType == 1 && !nMode)
        sub_000000014011D040(pUnit);

    if (STATES_CheckState(pUnit, 1))
        return;
    if ((nHitClass & 0xF0) == 0xA0)
        return;

    if (nType == 1)
    {
        MonSoundsRecord* pMonSoundsTxtRecord = sub_000000014011BB00(pUnit);
        if (pMonSoundsTxtRecord)
        {
            int nSound;
            int nDelay;
            if (nMode == 3 || nMode == 0xD)
            {
                if (sub_00000001400EE680(pUnit, 0))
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
                sub_00000001400F0180(nSound, pUnit, nDelay, nullptr, false);
            if (nSound == 0x2E9)
            {
                sub_00000001400F0180(nSound + 1, pUnit, 0, nullptr, false);
                sub_00000001400F0180(nSound + 2, pUnit, 0, nullptr, false);
            }
        }
    }
    else if (nType == 0)
    {
        D2UnitSndPlayerStrc* pRecord = UNITSND_GetPlayerSoundRecord(sub_000000014011B9D0(pUnit));
        if (pRecord)
        {
            int nSound;
            int nDelay;
            if (nMode == 4 || nMode == 0x13)
            {
                if (sub_00000001400EE680(pUnit, 0))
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
                sub_00000001400F0180(nSound, pUnit, nDelay, nullptr, false);
        }
    }

done:
    UNITSND_WriteSoundTick(pUnit, GAME_GetTickCount());
    g_0000000141C7D280 = GAME_GetTickCount();
}
