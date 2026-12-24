#include "D2Assert.h"

#pragma pack(push, 4)
struct Playback_14011CF50
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
};
struct Entry_1405A1630
{
    int n00;                                    // 0x00
    int nRecord;                                // 0x04
    int n08;                                    // 0x08
    void* pKey;                                 // 0x0C
    char aUnk14[0x2C - 0x14];
    Playback_14011CF50* pPlayback;              // 0x2C
};
#pragma pack(pop)

extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068

struct SoundNode_14011CF50
{
    void* pSound;                               // 0x00
    SoundNode_14011CF50* pNext;                 // 0x08
};
struct Unit_000000014010F610
{
    char pad00[0xC0];
    SoundNode_14011CF50* pSounds;               // 0xC0
};
struct Record_14011CF50
{
    char pad00[0x68];
    int nSound;                                 // 0x68
};

Record_14011CF50* sub_000000014011BB00(Unit_000000014010F610* pUnit);   // 0x000000014011BB00
bool sub_00000001400F0B30(void* pKey, int nIndex);   // 0x00000001400F0B30
void sub_00000001400EE480(void*, Unit_000000014010F610*, int);   // 0x00000001400EE480
void sub_00000001400F0710(void* pOwner, int nArg1, int nArg2, int nReason);   // 0x00000001400F0710
// The third argument is never set at any call site (LTCG dropped it, build/ltcg_dropped_args.json); its value here is a placeholder.

inline bool IsPlaying_14011CF50(void* pKey)
{
    if (!pKey)
        return false;
    Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
    for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
    {
        if ((*pp)->pKey == pKey)
            return (*pp)->pPlayback && (*pp)->pPlayback->p08;
    }
    return false;
}

// Ends the unit's own looping sound among those it plays: fades it when it is playing, stops it otherwise.
// 0x000000014011CF50
void sub_000000014011CF50(Unit_000000014010F610* pUnit)
{
    D2_ASSERT(pUnit);
    SoundNode_14011CF50* pNode = pUnit->pSounds;
    while (pNode)
    {
        SoundNode_14011CF50* pNext = pNode->pNext;
        void* pSound = pNode->pSound;
        Record_14011CF50* pRecord = sub_000000014011BB00(pUnit);
        if (sub_00000001400F0B30(pSound, pRecord == nullptr ? 0 : pRecord->nSound))
        {
            if (IsPlaying_14011CF50(pSound))
                sub_00000001400EE480(pSound, pUnit, 1);
            else
                sub_00000001400F0710(pSound, 0, 0, 6);
        }
        pNode = pNext;
    }
}
