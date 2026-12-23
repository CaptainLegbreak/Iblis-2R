#include "D2Assert.h"

#pragma pack(push, 4)
struct Playback_140142370
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
};
struct Entry_140610610
{
    int n00;                                    // 0x00
    int nRecord;                                // 0x04
    int n08;                                    // 0x08
    void* pKey;                                 // 0x0C
    char aUnk14[0x2C - 0x14];
    Playback_140142370* pPlayback;              // 0x2C
};
#pragma pack(pop)

extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8

struct SoundNode_140142370
{
    void* pSound;                               // 0x00
    SoundNode_140142370* pNext;                 // 0x08
};
struct Unit_0000000140130B20
{
    char pad00[0xC0];
    SoundNode_140142370* pSounds;               // 0xC0
};
struct Record_140142370
{
    char pad00[0x68];
    int nSound;                                 // 0x68
};

Record_140142370* sub_0000000140140F20(Unit_0000000140130B20* pUnit);   // 0x0000000140140F20
bool sub_000000014010FEE0(void* pKey, int nIndex);   // 0x000000014010FEE0
void sub_000000014010D840(void*, Unit_0000000140130B20*, int);   // 0x000000014010D840
void sub_000000014010FAC0(void* pOwner, int nArg1, int nArg2, int nReason);   // 0x000000014010FAC0
// The third argument is never set at any call site (LTCG dropped it, build/ltcg_dropped_args.json); its value here is a placeholder.

inline bool IsPlaying_140142370(void* pKey)
{
    if (!pKey)
        return false;
    Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
    for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
    {
        if ((*pp)->pKey == pKey)
            return (*pp)->pPlayback && (*pp)->pPlayback->p08;
    }
    return false;
}

// Ends the unit's own looping sound among those it plays: fades it when it is playing, stops it otherwise.
// 0x0000000140142370
void sub_0000000140142370(Unit_0000000140130B20* pUnit)
{
    D2_ASSERT(pUnit);
    SoundNode_140142370* pNode = pUnit->pSounds;
    while (pNode)
    {
        SoundNode_140142370* pNext = pNode->pNext;
        void* pSound = pNode->pSound;
        Record_140142370* pRecord = sub_0000000140140F20(pUnit);
        if (sub_000000014010FEE0(pSound, pRecord == nullptr ? 0 : pRecord->nSound))
        {
            if (IsPlaying_140142370(pSound))
                sub_000000014010D840(pSound, pUnit, 1);
            else
                sub_000000014010FAC0(pSound, 0, 0, 6);
        }
        pNode = pNext;
    }
}
