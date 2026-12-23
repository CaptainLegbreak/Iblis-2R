// iblis: std:c++17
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
struct Sound
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int GetName(int* p1, int n2, int n3, void* p4);   // 0x50
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual int GetLengthNow(unsigned int* pnLength, unsigned int nUnit);   // 0xC0
    virtual int GetFormatNow(int* pType, int* pFormat, int* pnChannels, int* pnBits);   // 0xC8
    char unk0x008[0x1B8];
    int nOpenState;                         // 0x1C0

    bool IsReady() const
    {
        const int nState = nOpenState;
        return nState == 0 || nState == 7;
    }
    int GetFirst(int* p1, int n2, int n3, void* p4) { return IsReady() ? GetName(p1, n2, n3, p4) : 0x36; }
    int GetFormat(int* pType, int* pFormat, int* pnChannels, int* pnBits) { return IsReady() ? GetFormatNow(pType, pFormat, pnChannels, pnBits) : 0x36; }
    int GetLength(unsigned int* pnLength, unsigned int nUnit) { return IsReady() ? GetLengthNow(pnLength, nUnit) : 0x36; }
};
struct SoundData
{
    char unk0x00[0x10];
    Sound* pSound;                          // 0x10
};
struct Source;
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
struct Owner_140D593E0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(); virtual void v64();
    virtual bool GetFrequency(EntryRef* pRef, unsigned int* pnFrequency, void* p3);   // 0x208
};

// Reads a sound's file type, channels, bits, length in samples and length in milliseconds; each may be left out.
// 0x0000000140D5CA60
bool sub_0000000140D5CA60(Owner_140D593E0* pOwner, EntryRef* pRef, int* pnType, int* pnChannels, int* pnBits, int* pnFirst, unsigned int* pnSamples, float* pfMilliseconds)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    if (!pRef->pEntry->pSource)
        return false;
    Sound* pSound = pRef->pEntry->pData->pSound;
    if (!pSound)
        return false;
    if (pnFirst && pSound->GetFirst(pnFirst, 0, 0, nullptr) != 0)
        *pnFirst = 0;
    int nType;
    int nChannels = 0;
    int nBits = 0;
    if (pSound->GetFormat(&nType, nullptr, &nChannels, &nBits) != 0)
        return false;
    if (pnType)
    {
        switch (nType)
        {
        case 6:
            *pnType = 3;
            break;
        case 12:
            *pnType = 1;
            break;
        case 19:
            *pnType = 0;
            break;
        case 27:
            *pnType = 2;
            break;
        default:
            *pnType = 4;
            break;
        }
    }
    if (pnChannels)
        *pnChannels = nChannels;
    if (pnBits)
        *pnBits = nBits;
    unsigned int nSamples;
    const int nResult = pSound->GetLength(&nSamples, 2);
    if (pnSamples)
        *pnSamples = nSamples;
    unsigned int nFrequency;
    const bool bFrequency = pOwner->GetFrequency(pRef, &nFrequency, nullptr);
    if (nResult == 0 && bFrequency && pfMilliseconds)
        *pfMilliseconds = static_cast<float>(nSamples) / static_cast<float>(nFrequency) * 1000.0f;
    return true;
}
