#include <atomic>
// The shared pointer's control block.
struct RefCount
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C
};
struct Vector_140D99F20
{
    float x;
    float y;
    float z;
};

struct Key_140D80C90;
struct Rolloff
{
    const Key_140D80C90* pKeys;             // 0x00
    int nKeys;                              // 0x08
};
struct RolloffPointer
{
    const Rolloff* pKeys;                   // 0x00
};
// One bit for each of a sound's settings.
struct SettingBits
{
    unsigned int aBits[1];

    bool Test(unsigned long long nBit) const { return (aBits[nBit >> 5] & (1u << (nBit & 0x1F))) != 0; }
};
struct Source
{
    unsigned long long nHandle;             // 0x00
    int nGroup;                             // 0x08
    float fPriority;                        // 0x0C
    unsigned int nPositionUnit;             // 0x10
    unsigned int nPosition;                 // 0x14
    float fPitch;                           // 0x18
    float fSpread;                          // 0x1C
    float fVolume;                          // 0x20
    float f24;                              // 0x24
    float f28;                              // 0x28
    int nLoops;                             // 0x2C
    unsigned int nLoopStart;                // 0x30
    unsigned int nLoopEnd;                  // 0x34
    int nStartUnit;                         // 0x38
    int nEndUnit;                           // 0x3C
    Vector_140D99F20 tPosition;             // 0x40
    Vector_140D99F20 tVelocity;             // 0x4C
    Vector_140D99F20 tCone;                 // 0x58
    float fMinDistance;                     // 0x64
    float fMaxDistance;                     // 0x68
    char unk0x6C[4];
    const RolloffPointer* pRolloff;         // 0x70
    char unk0x78[8];
    float aLevels[8];                       // 0x80
    bool bStopped;                          // 0xA0
    SettingBits tChanged;                   // 0xA4
    SettingBits tSet;                       // 0xA8
};
struct SoundFile
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int GetDefaultsNow(float* pfValue, float* p3, void* p4, void* p5);   // 0x50
    char unk0x008[0x1B8];
    int nOpenState;                         // 0x1C0

    bool IsReady() const { return nOpenState == 0 || nOpenState == 7; }
    int GetDefaults(float* pfValue, void* p3) { return IsReady() ? GetDefaultsNow(pfValue, nullptr, nullptr, nullptr) : 0x36; }
};
struct SoundData
{
    char unk0x00[0x10];
    SoundFile* pFile;                       // 0x10
};
struct Entry
{
    char unk0x00[8];
    RefCount* pRep;                         // 0x08
    Source* pSource;                        // 0x10
    char unk0x18[8];
    SoundData* pData;                       // 0x20
};
// A reference to an entry.
struct EntryRef
{
    Entry* pEntry;

    bool IsEmpty() const { return pEntry->pRep ? pEntry->pRep->nUses.load() == 0 : true; }
};
struct Channel_Group;
struct GroupPtr { void* pGroup; RefCount* pRep; };
struct Owner_140D593E0
{
    char unk0x000[0x158];
    GroupPtr* pGroups;                      // 0x158
    unsigned long long nGroups;             // 0x160
};
int sub_0000000140D81310(unsigned long long nHandle, bool* pResult);   // 0x0000000140D81310
int sub_0000000140D7FA20(unsigned long long nHandle, float fSpeed);   // 0x0000000140D7FA20
int sub_0000000140D7F820(unsigned long long nHandle, float fVolume);   // 0x0000000140D7F820
int sub_0000000140D80E20(unsigned long long nHandle, float fAngle);   // 0x0000000140D80E20
int sub_0000000140D7FC20(unsigned long long nHandle, float fSpeed);   // 0x0000000140D7FC20
int sub_0000000140D81080(unsigned long long nHandle, float fGain);   // 0x0000000140D81080
int sub_0000000140D80250(unsigned long long nHandle, unsigned int nValue, unsigned int nUnit);   // 0x0000000140D80250
int sub_0000000140D81400(unsigned long long nHandle, int nValue);   // 0x0000000140D81400
int sub_0000000140D814F0(unsigned long long nHandle, int nValue);   // 0x0000000140D814F0
int sub_0000000140D80140(unsigned long long nHandle, unsigned int nValue);   // 0x0000000140D80140
int sub_0000000140D81710(unsigned long long nHandle, unsigned int nStart, int nStartUnit, unsigned int nEnd, int nEndUnit);   // 0x0000000140D81710
int sub_0000000140D80490(unsigned long long nHandle, void* pData);   // 0x0000000140D80490
int sub_0000000140D80680(unsigned long long nHandle, const Vector_140D99F20* pPosition, const Vector_140D99F20* pVelocity);   // 0x0000000140D80680
int sub_0000000140D80B30(unsigned long long nHandle, const Vector_140D99F20* pPosition);   // 0x0000000140D80B30
int sub_0000000140D80780(unsigned long long nHandle, float fMin, float fMax);   // 0x0000000140D80780
int sub_0000000140D80C90(unsigned long long nHandle, const Key_140D80C90* pKeys, int nKeys);   // 0x0000000140D80C90
int sub_0000000140D7FE30(unsigned long long nHandle, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8);   // 0x0000000140D7FE30
int sub_0000000140D7FCF0(unsigned long long nHandle, float* pfValue);   // 0x0000000140D7FCF0

// Whether a handle still names a channel.
inline bool IsValid(unsigned long long nHandle)
{
    bool bPlaying = false;
    const int nResult = sub_0000000140D81310(nHandle, &bPlaying);
    return nResult != 0xB && nResult != 0x24;
}

// Hands the sound engine every setting that changed, or that was ever set when bAll says so.
// 0x0000000140D593E0
bool sub_0000000140D593E0(Owner_140D593E0* pOwner, EntryRef* pRef, bool bAll)
{
    Source* pSource = pRef->pEntry->pSource;
    if (!pSource)
        return false;
    SoundData* pData = pRef->pEntry->pData;
    if (!pData)
        return false;
    SoundFile* pFile = pData->pFile;
    if (!pFile)
        return false;
    const unsigned long long nHandle = pSource->nHandle;
    if (!nHandle || pSource->bStopped)
        return true;
    // Not original: one variable for the three values asked for, which gives them the one stack slot they have.
    union
    {
        bool bPlaying;
        float fValue;
    };
    bPlaying = false;
    const int nResult = sub_0000000140D81310(nHandle, &bPlaying);
    if (nResult == 0xB || nResult == 0x24)
        return true;
    for (int nSetting = 0; nSetting < 23; ++nSetting)
    {
        if (!pSource->tChanged.Test(nSetting) && !(bAll && pSource->tSet.Test(nSetting)))
            continue;
        switch (nSetting)
        {
        case 0:
        {
            fValue = 1.0f;
            if (pFile->GetDefaults(&fValue, nullptr) != 0)
                return false;
            const float fNew = fValue * pSource->fPitch;
            const unsigned long long nChannel = pSource->nHandle;
            fValue = fNew;
            sub_0000000140D7FA20(nChannel, fNew);
            break;
        }
        case 2:
            sub_0000000140D7F820(pSource->nHandle, pSource->fVolume);
            break;
        case 3:
            sub_0000000140D80E20(pSource->nHandle, pSource->f24);
            break;
        case 1:
            sub_0000000140D7FC20(pSource->nHandle, pSource->fSpread);
            break;
        case 4:
            sub_0000000140D81080(pSource->nHandle, pSource->f28);
            break;
        case 9:
            sub_0000000140D80250(pSource->nHandle, pSource->nPosition, pSource->nPositionUnit);
            break;
        case 5:
            if (sub_0000000140D81400(pSource->nHandle, pSource->nLoops != 0 ? 2 : 1) != 0)
                continue;
            sub_0000000140D814F0(pSource->nHandle, pSource->nLoops);
            break;
        case 7:
            sub_0000000140D80140(pSource->nHandle, 256 - static_cast<int>(pSource->fPriority * 256.0f));
            break;
        case 6:
            if (sub_0000000140D81710(pSource->nHandle, pSource->nLoopStart, pSource->nStartUnit, pSource->nLoopEnd, pSource->nEndUnit) != 0)
                continue;
            break;
        case 8:
            if (static_cast<unsigned int>(pSource->nGroup) >= pOwner->nGroups)
                continue;
            sub_0000000140D80490(pSource->nHandle, pOwner->pGroups[pSource->nGroup].pGroup);
            break;
        case 12:
            sub_0000000140D80680(pSource->nHandle, &pSource->tPosition, nullptr);
            break;
        case 13:
            sub_0000000140D80680(pSource->nHandle, nullptr, &pSource->tVelocity);
            break;
        case 14:
            sub_0000000140D80B30(pSource->nHandle, &pSource->tCone);
            break;
        case 15:
            sub_0000000140D80780(pSource->nHandle, pSource->fMinDistance, pSource->fMaxDistance);
            break;
        case 16:
            if (pSource->pRolloff && pSource->pRolloff->pKeys)
                sub_0000000140D80C90(pSource->nHandle, pSource->pRolloff->pKeys->pKeys, pSource->pRolloff->pKeys->nKeys);
            break;
        case 10:
        {
            sub_0000000140D7FE30(pSource->nHandle, pSource->aLevels[0], pSource->aLevels[1], pSource->aLevels[2], pSource->aLevels[3], pSource->aLevels[4], pSource->aLevels[5], pSource->aLevels[6], pSource->aLevels[7]);
            const unsigned long long nChannel = pSource->nHandle;
            fValue = 0.0f;
            sub_0000000140D7FCF0(nChannel, &fValue);
            sub_0000000140D7FC20(pSource->nHandle, fValue);
            break;
        }
        case 11:
            sub_0000000140D7FE30(pSource->nHandle, pSource->aLevels[0], pSource->aLevels[1], pSource->aLevels[2], pSource->aLevels[3], pSource->aLevels[4], pSource->aLevels[5], pSource->aLevels[6], pSource->aLevels[7]);
            break;
        }
    }
    pSource->tChanged.aBits[0] = 0;
    return true;
}
