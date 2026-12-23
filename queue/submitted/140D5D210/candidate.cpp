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
struct Source
{
    unsigned int nHandle;                   // 0x00
    char unk0x04[0x2C];
    int nLoopStart;                         // 0x30
    int nLoopEnd;                           // 0x34
    int nStartUnit;                         // 0x38
    int nEndUnit;                           // 0x3C
    float fInsideAngle;                     // 0x40
    float fOutsideAngle;                    // 0x44
    float fOutsideVolume;                   // 0x48
};
struct Entry
{
    char unk0x00[8];
    RefCount* pRep;                         // 0x08
    Source* pSource;                        // 0x10
};
// A reference to an entry.
struct EntryRef
{
    Entry* pEntry;

    bool IsEmpty() const { return pEntry->pRep ? pEntry->pRep->nUses.load() == 0 : true; }
};
struct Owner_140D593E0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual bool IsPlaying(EntryRef* pRef);   // 0x1B0
};
struct ChannelReal
{
    char unk0x00[0x48];
    unsigned int nMode;                     // 0x48  0x10: placed in the world
};
struct Channel
{
    char unk0x000[0x90];
    ChannelReal* pReal;                     // 0x090
    char unk0x098[0x78];
    unsigned int nHandle;                   // 0x110
    char unk0x114[0x100];
    float fInsideAngle;                     // 0x214
    float fOutsideAngle;                    // 0x218
    float fOutsideVolume;                   // 0x21C
    char unk0x220[0x80];
};
struct System
{
    char unk0x0000[0x08];
    System* pNext;                          // 0x0008 (the next system's link)
    char unk0x0010[0x238];
    int nChannels;                          // 0x0248
    char unk0x024C[4];
    Channel* pChannels;                     // 0x0250
    char unk0x0258[0x934C];
    unsigned int nIndex;                    // 0x95A4
};
struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System* NextSystem(System* pSystem)
{
    System* pLink = pSystem->pNext;
    return pLink ? reinterpret_cast<System*>(reinterpret_cast<char*>(pLink) - 8) : nullptr;
}
// Finds a handle's channel: the system's index in the top 4 bits, the channel's in bits 16 to 27, its use in the low 16.
inline int FindChannel(unsigned int nHandle, Channel** ppChannel)
{
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nSystem = nHandle >> 28;
    if ((nHandle & 0xFFFF) != 0)
    {
        System* pHead = static_cast<System*>(g_0000000141998658->pFirst);
        for (System* pSystem = NextSystem(pHead); pSystem != pHead; pSystem = NextSystem(pSystem))
        {
            if (pSystem->nIndex == nSystem)
            {
                Channel* pChannels = pSystem->pChannels;
                if (pChannels == nullptr)
                    return 0x4F;
                if (static_cast<int>(nIndex) >= pSystem->nChannels)
                    return 0x24;
                Channel* pChannel = &pChannels[nIndex];
                if ((nHandle & 0xFFFF) != 0xFFFF && pChannel->nHandle != nHandle)
                    return static_cast<unsigned int>((pChannel->nHandle & 0xFFFF) - (nHandle & 0xFFFF)) >= 2 ? 0xB : 0x24;
                *ppChannel = pChannel;
                return 0;
            }
        }
    }
    return 0x24;
}

inline int GetCone(Channel* pChannel, float* pfInside, float* pfOutside, float* pfVolume)
{
    if (!pChannel->pReal)
        return 0x24;
    if (!(pChannel->pReal->nMode & 0x10))
        return 0x2F;
    *pfInside = pChannel->fInsideAngle;
    *pfOutside = pChannel->fOutsideAngle;
    *pfVolume = pChannel->fOutsideVolume;
    return 0;
}
inline int GetConeSettings(unsigned int nHandle, float* pfInside, float* pfOutside, float* pfVolume)
{
    Channel* pChannel;
    const int nResult = FindChannel(nHandle, &pChannel);
    if (nResult != 0)
    {
        *pfVolume = 0.0f;
        *pfOutside = 0.0f;
        *pfInside = 0.0f;
        return nResult;
    }
    return GetCone(pChannel, pfInside, pfOutside, pfVolume);
}

// Reads the three values of a sound's cone; those of a playing one are fetched from its channel first.
// 0x0000000140D5D210
bool sub_0000000140D5D210(Owner_140D593E0* pOwner, EntryRef* pRef, float* pfInside, float* pfOutside, float* pfVolume)
{
    EntryRef* const pSound = pRef;
    if (!pSound->pEntry || pSound->IsEmpty())
        return false;
    // Not original: the entry is kept in the parameter's own variable, which settles the registers.
    Source*& pSource = reinterpret_cast<Source*&>(pRef);
    pSource = pSound->pEntry->pSource;
    if (!pSource)
        return false;
    if (pOwner->IsPlaying(pSound))
    {
        float fInside;
        float fOutside;
        float fVolume;
        if (GetConeSettings(pSource->nHandle, &fInside, &fOutside, &fVolume) != 0)
            return false;
        pSource->fInsideAngle = fInside;
        pSource->fOutsideAngle = fOutside;
        pSource->fOutsideVolume = fVolume;
    }
    *pfInside = pSource->fInsideAngle;
    *pfOutside = pSource->fOutsideAngle;
    *pfVolume = pSource->fOutsideVolume;
    return true;
}
