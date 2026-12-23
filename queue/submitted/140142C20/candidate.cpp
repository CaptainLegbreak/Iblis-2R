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
struct Unit_0000000140130B20;
struct Object_0000000140141140;
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern HitClassSound g_00000001419E72B0[];   // 0x00000001419E72B0
extern int g_0000000141D6C36C;   // 0x0000000141D6C36C
extern SoundInstance** g_0000000141E122A0;   // 0x0000000141E122A0
// iblis: differs the same object under the type this unit uses
extern unsigned long long g_0000000141E122A8;   // 0x0000000141E122A8
int sub_0000000140140E60(Unit_0000000140130B20* pUnit);   // 0x0000000140140E60
// iblis: differs the same object under the type this unit uses
int sub_0000000140283B00(D2UnitStrc* pUnit);   // 0x0000000140283B00
unsigned int sub_0000000140141140(Object_0000000140141140* pObject, int nIndex);   // 0x0000000140141140
void* sub_000000014010F530(int nSoundId, void* pUnit, unsigned int nDelay, void* p4, bool b5);   // 0x000000014010F530
// iblis: differs its result, the new sound's handle, and the delay are used here
MonSoundsRecord* sub_0000000140140F20(Unit_0000000140130B20* pUnit);   // 0x0000000140140F20
// iblis: differs the sounds record, whose fields are used here
void* sub_000000014010DA40(void* pUnit, int nUnk);   // 0x000000014010DA40
// iblis: differs the same object under the type this unit uses
int sub_00000001401ABF70(int nMax);   // 0x00000001401ABF70
void sub_0000000140142370(Unit_0000000140130B20* pUnit);   // 0x0000000140142370

template<class T> inline T* As(Unit* pUnit) { return reinterpret_cast<T*>(pUnit); }
inline int GAME_GetTickCount() { return g_0000000141E11688->nTick; }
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
    return g_00000001419E72B0[nIndex].nSound;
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

// Plays a unit's attack sound: a player's by its weapon, a monster's by its sounds record, with the weapon's sound after it.
// 0x0000000140142C20
void sub_0000000140142C20(Unit* pUnit, int nMode, int bDelay)
{
    const int nType = sub_0000000140140E60(As<Unit_0000000140130B20>(pUnit));
    if (nType == 0)
    {
        const int nDirection = sub_0000000140283B00(As<D2UnitStrc>(pUnit));
        const int nSound = UNITSND_GetDirectionRate(pUnit, nDirection);
        unsigned int nRate = sub_0000000140141140(As<Object_0000000140141140>(pUnit), nDirection);
        if (!bDelay)
            nRate = 0;
        sub_000000014010F530(nSound, pUnit, nRate, nullptr, false);
        UNITSND_WriteSoundTick(pUnit, GAME_GetTickCount());
        return;
    }
    if (nType != 1)
        return;
    MonSoundsRecord* const pRecord = sub_0000000140140F20(As<Unit_0000000140130B20>(pUnit));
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
        if (static_cast<unsigned int>(GAME_GetTickCount() - g_0000000141D6C36C) < 15)
            bPlay = 0;
        if (sub_000000014010DA40(pUnit, 0))
            bBusy = true;
    }
    if (!bBusy && bPlay && sub_00000001401ABF70(100) < nChance)
    {
        sub_0000000140142370(As<Unit_0000000140130B20>(pUnit));
        sub_000000014010F530(nSound, pUnit, nDelay, nullptr, false);
        UNITSND_WriteSoundTick(pUnit, GAME_GetTickCount());
        g_0000000141D6C36C = GAME_GetTickCount();
    }

    int nSpeed = UNITS_GetAnimSpeed(pUnit);
    if (!nSpeed)
        nSpeed = 1;
    nSound = nMode == 4 ? pRecord->nWeapon1 : pRecord->nWeapon2;
    unsigned int nRate = nMode == 4 ? pRecord->nWeapon1Delay : pRecord->nWeapon2Delay;
    nRate = ((nRate << 8) + 0x80) / nSpeed;
    const int nVolume = nMode == 4 ? pRecord->nWeapon1Volume : pRecord->nWeapon2Volume;
    void* const hSound = sub_000000014010F530(nSound, pUnit, nRate, nullptr, false);
    if (hSound)
        SOUNDINST_SetVolume(hSound, nVolume);
}
