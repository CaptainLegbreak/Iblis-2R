// Iblis-Codex: UNITSND_PlayAttackSound (Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct Unit
{
    int nType;                              // 0x000
    char aPad004[0x64];
    short nAnimSpeed;                       // 0x068
    char aPad06A[0x5E];
    int nSfxTicks;                          // 0x0C8
};
struct Settings_077F30
{
    char aPad00[0x14];
    int nTick;                         // 0x14
};
struct MonSoundsRecord
{
    char aPad00[4];
    int nAttack1;                           // 0x04
    int nAttack1Delay;                      // 0x08
    int nAttack1Chance;                     // 0x0C
    int nWeapon1;                           // 0x10
    int nWeapon1Delay;                      // 0x14
    int nWeapon1Volume;                     // 0x18
    int nAttack2;                           // 0x1C
    int nAttack2Delay;                      // 0x20
    int nAttack2Chance;                     // 0x24
    int nWeapon2;                           // 0x28
    int nWeapon2Delay;                      // 0x2C
    int nWeapon2Volume;                     // 0x30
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
struct HitClassSound
{
    int nSound;                             // 0x00
    int nUnk04;                             // 0x04
};
struct Unit_000000014010F610;
struct Object_000000014011BD20;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern HitClassSound g_00000001418F8250[];   // 0x00000001418F8250
extern int g_0000000141C7D280;   // 0x0000000141C7D280
extern SoundInstance** g_0000000141D23060;   // 0x0000000141D23060
// iblis: differs the same object under the type this unit uses
extern unsigned long long g_0000000141D23068;   // 0x0000000141D23068
int sub_000000014011BA40(Unit_000000014010F610* pUnit);   // 0x000000014011BA40
// iblis: differs the same object under the type this unit uses
int sub_000000014023CB60(D2UnitStrc* pUnit);   // 0x000000014023CB60
unsigned int sub_000000014011BD20(Object_000000014011BD20* pObject, int nIndex);   // 0x000000014011BD20
void* sub_00000001400F0180(int nSoundId, void* pUnit, unsigned int nDelay, void* p4, bool b5);   // 0x00000001400F0180
// iblis: differs its result, the new sound's handle, and the delay are used here
MonSoundsRecord* sub_000000014011BB00(Unit_000000014010F610* pUnit);   // 0x000000014011BB00
// iblis: differs the sounds record, whose fields are used here
void* sub_00000001400EE680(void* pUnit, int nUnk);   // 0x00000001400EE680
// iblis: differs the same object under the type this unit uses
int sub_000000014016E620(int nMax);   // 0x000000014016E620
void sub_000000014011CF50(Unit_000000014010F610* pUnit);   // 0x000000014011CF50

template<class T> inline T* As(Unit* pUnit) { return reinterpret_cast<T*>(pUnit); }
inline int GAME_GetTickCount() { return g_0000000141D22448->nTick; }
inline void UNITSND_WriteSoundTick(Unit* pUnit, int nTicks)
{
    D2_ASSERT(pUnit);
    pUnit->nSfxTicks = nTicks;
}
inline short UNITS_GetAnimSpeed(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nAnimSpeed;
}
inline int UNITSND_GetDirectionRate(Unit* pUnit, int nDirection)
{
    const int nIndex = nDirection & 15;
    D2_ASSERT(nIndex >= 0 && nIndex < 14);
    return g_00000001418F8250[nIndex].nSound;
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

// Plays a unit's attack sound: a player's by its weapon, a monster's by its sounds record, with the weapon's sound after it.
// 0x000000014011D800
void sub_000000014011D800(Unit* pUnit, int nMode, int bDelay)
{
    const int nType = sub_000000014011BA40(As<Unit_000000014010F610>(pUnit));
    if (nType == 0)
    {
        const int nDirection = sub_000000014023CB60(As<D2UnitStrc>(pUnit));
        const int nSound = UNITSND_GetDirectionRate(pUnit, nDirection);
        unsigned int nRate = sub_000000014011BD20(As<Object_000000014011BD20>(pUnit), nDirection);
        if (!bDelay)
            nRate = 0;
        sub_00000001400F0180(nSound, pUnit, nRate, nullptr, false);
        UNITSND_WriteSoundTick(pUnit, GAME_GetTickCount());
        return;
    }
    if (nType != 1)
        return;
    MonSoundsRecord* const pRecord = sub_000000014011BB00(As<Unit_000000014010F610>(pUnit));
    if (!pRecord)
        return;

    int nSound = nMode == 4 ? pRecord->nAttack1 : pRecord->nAttack2;
    int nDelay = nMode == 4 ? pRecord->nAttack1Delay : pRecord->nAttack2Delay;
    if (!bDelay)
        nDelay = 0;
    const int nChance = nMode == 4 ? pRecord->nAttack1Chance : pRecord->nAttack2Chance;

    int bPlay = 1;
    if (!nSound)
        bPlay = 0;
    bool bBusy = false;
    if (static_cast<unsigned int>(nChance) < 100)
    {
        if (static_cast<unsigned int>(GAME_GetTickCount() - g_0000000141C7D280) < 15)
            bPlay = 0;
        if (sub_00000001400EE680(pUnit, 0))
            bBusy = true;
    }
    if (!bBusy && bPlay && sub_000000014016E620(100) < nChance)
    {
        sub_000000014011CF50(As<Unit_000000014010F610>(pUnit));
        sub_00000001400F0180(nSound, pUnit, nDelay, nullptr, false);
        UNITSND_WriteSoundTick(pUnit, GAME_GetTickCount());
        g_0000000141C7D280 = GAME_GetTickCount();
    }

    int nSpeed = UNITS_GetAnimSpeed(pUnit);
    if (!nSpeed)
        nSpeed = 1;
    nSound = nMode == 4 ? pRecord->nWeapon1 : pRecord->nWeapon2;
    unsigned int nRate = nMode == 4 ? pRecord->nWeapon1Delay : pRecord->nWeapon2Delay;
    nRate = ((nRate << 8) + 0x80) / nSpeed;
    const int nVolume = nMode == 4 ? pRecord->nWeapon1Volume : pRecord->nWeapon2Volume;
    void* const hSound = sub_00000001400F0180(nSound, pUnit, nRate, nullptr, false);
    if (hSound)
        SOUNDINST_SetVolume(hSound, nVolume);
}
