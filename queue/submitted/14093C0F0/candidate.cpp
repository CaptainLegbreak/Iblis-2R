extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

__forceinline void Free_140937A30(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A counted reference to a shared object.
struct Ref_14093C0F0
{
    Shared_0000000140614050* pShared;

    __forceinline static void Release(Shared_0000000140614050* p)
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            Free_140937A30(p);
        }
    }
    __forceinline Ref_14093C0F0& operator=(const Ref_14093C0F0& other)
    {
        Shared_0000000140614050* pNew = other.pShared;
        if (pNew != pShared)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->nRefs);
            Shared_0000000140614050* pOld = pShared;
            pShared = pNew;
            Release(pOld);
        }
        return *this;
    }
    __forceinline void Reset()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
        {
            pShared = nullptr;
            Release(pOld);
        }
    }
};

struct MemberA_14093C730;
void sub_000000014093CC40(MemberA_14093C730* pThis, const MemberA_14093C730* pOther);   // 0x000000014093CC40

struct Range_14093C0F0
{
    void* pData;                            // 0x00
    void* pNext;                            // 0x08
};
struct Desc_14093C0F0
{
    char aFormat[0x40];                     // 0x00
    int nWidth;                             // 0x40
    int nHeight;                            // 0x44
    int nDepth;                             // 0x48

    __forceinline Desc_14093C0F0& operator=(const Desc_14093C0F0& tOther)
    {
        sub_000000014093CC40((MemberA_14093C730*)aFormat, (const MemberA_14093C730*)tOther.aFormat);
        nWidth = tOther.nWidth;
        nHeight = tOther.nHeight;
        nDepth = tOther.nDepth;
        return *this;
    }
};
struct Buffer_14093C0F0
{
    Range_14093C0F0 tRange;                 // 0x00
    Desc_14093C0F0 tDesc;                   // 0x10
};

struct Object_14093C0F0
{
    char unk0x000[0x360];
    Buffer_14093C0F0** ppBuffers;           // 0x360
    int nBuffers;                           // 0x368
    Ref_14093C0F0* pStages;                 // 0x370
    char unk0x378[8];
    Ref_14093C0F0 tStage;                   // 0x380
    Buffer_14093C0F0 tCurrent;              // 0x388

    bool sub_000000014093C0F0(const Ref_14093C0F0& tDone, bool bFailed, bool* pbFinished);
};

// When tDone is the current stage: goes back to the first stage while there is a buffer with a successor, or else
// says the work is finished and drops the stage.
// 0x000000014093C0F0
bool Object_14093C0F0::sub_000000014093C0F0(const Ref_14093C0F0& tDone, bool bFailed, bool* pbFinished)
{
    if (tDone.pShared == tStage.pShared)
    {
        if (!bFailed && nBuffers && ppBuffers[0]->tRange.pNext)
        {
            tStage = pStages[0];
            tCurrent = *ppBuffers[0];
            return true;
        }
        *pbFinished = true;
        tStage.Reset();
        return true;
    }
    return false;
}
