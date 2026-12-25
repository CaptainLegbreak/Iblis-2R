// Plays the item's use sound for a client message, at most once a second for the default sound.
#include "D2Assert.h"

struct SoundRecord_14011DDF0
{
    unsigned char a00[0x44];
    int nSound8;                    // 0x44
    int nSound9;                    // 0x48
    int nSound10;                   // 0x4C
    int nSound11;                   // 0x50
};
struct Unit_14011DDF0
{
    unsigned char a00[0xC8];
    unsigned int nLastSoundTick;    // 0xC8
};
struct Clock_14011DDF0
{
    unsigned char a00[0x14];
    unsigned int nTick;             // 0x14
};

int sub_000000014011BA40(Unit_14011DDF0* pUnit);   // 0x000000014011BA40
// iblis: differs the same object, seen through the types this unit names
SoundRecord_14011DDF0* sub_000000014011BB00(Unit_14011DDF0* pUnit);   // 0x000000014011BB00
// iblis: differs the same object, seen through the types this unit names
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
extern Clock_14011DDF0* g_0000000141D22448;   // 0x0000000141D22448
// iblis: differs the same object, seen through the types this unit names
extern int g_0000000141C7D280;   // 0x0000000141C7D280

inline void SetLastSoundTick(Unit_14011DDF0* pUnit, unsigned int nTick)
{
    D2_ASSERT(pUnit);
    pUnit->nLastSoundTick = nTick;
}
inline unsigned int GetLastSoundTick(Unit_14011DDF0* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nLastSoundTick;
}

// 0x000000014011DDF0
void sub_000000014011DDF0(Unit_14011DDF0* pUnit, int nMode)
{
    if (sub_000000014011BA40(pUnit) != 1)
        return;
    SoundRecord_14011DDF0* pRecord = sub_000000014011BB00(pUnit);
    if (!pRecord)
        return;
    const unsigned int nNow = g_0000000141D22448->nTick;
    int nSound;
    if (nMode == 8)
        nSound = pRecord->nSound8;
    else if (nMode == 9)
        nSound = pRecord->nSound9;
    else if (nMode == 10)
        nSound = pRecord->nSound10;
    else if (nMode == 11)
        nSound = pRecord->nSound11;
    else
        return;
    if (nSound == 0xA84 && nNow - GetLastSoundTick(pUnit) < 25)
        return;
    if (nSound)
    {
        SOUNDINST_PlaySound(nSound, pUnit, nullptr, nullptr, false);
        SetLastSoundTick(pUnit, g_0000000141D22448->nTick);
        g_0000000141C7D280 = g_0000000141D22448->nTick;
    }
    
}
