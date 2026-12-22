// Plays the item's use sound for a client message, at most once a second for the default sound.
#include "D2Assert.h"

struct SoundRecord_140143210
{
    unsigned char a00[0x44];
    int nSound8;                    // 0x44
    int nSound9;                    // 0x48
    int nSound10;                   // 0x4C
    int nSound11;                   // 0x50
};
struct Unit_140143210
{
    unsigned char a00[0xC8];
    unsigned int nLastSoundTick;    // 0xC8
};
struct Clock_140143210
{
    unsigned char a00[0x14];
    unsigned int nTick;             // 0x14
};

int sub_0000000140140E60(Unit_140143210* pUnit);   // 0x0000000140140E60
SoundRecord_140143210* sub_0000000140140F20(Unit_140143210* pUnit);   // 0x0000000140140F20
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
extern Clock_140143210* g_0000000141E11688;   // 0x0000000141E11688
extern unsigned int g_0000000141D6C36C;   // 0x0000000141D6C36C

inline void SetLastSoundTick(Unit_140143210* pUnit, unsigned int nTick)
{
    D2_ASSERT(pUnit);
    pUnit->nLastSoundTick = nTick;
}
inline unsigned int GetLastSoundTick(Unit_140143210* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nLastSoundTick;
}

// 0x0000000140143210
void sub_0000000140143210(Unit_140143210* pUnit, int nMode)
{
    if (sub_0000000140140E60(pUnit) != 1)
        return;
    SoundRecord_140143210* pRecord = sub_0000000140140F20(pUnit);
    if (!pRecord)
        return;
    const unsigned int nNow = g_0000000141E11688->nTick;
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
        sub_000000014010F530(nSound, pUnit, nullptr, nullptr, false);
        SetLastSoundTick(pUnit, g_0000000141E11688->nTick);
        g_0000000141D6C36C = g_0000000141E11688->nTick;
    }
    
}
