extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

__forceinline void Free_1408C61C0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A counted reference to a shared object.
struct Ref_1408CA880
{
    Shared_00000001405A5060* pShared;

    __forceinline static void Release(Shared_00000001405A5060* p)
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            Free_1408C61C0(p);
        }
    }
    __forceinline Ref_1408CA880& operator=(const Ref_1408CA880& other)
    {
        Shared_00000001405A5060* pNew = other.pShared;
        if (pNew != pShared)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->nRefs);
            Shared_00000001405A5060* pOld = pShared;
            pShared = pNew;
            Release(pOld);
        }
        return *this;
    }
    __forceinline void Reset()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
        {
            pShared = nullptr;
            Release(pOld);
        }
    }
};

struct MemberA_1408CAEC0;
void sub_00000001408CB3D0(MemberA_1408CAEC0* pThis, const MemberA_1408CAEC0* pOther);   // 0x00000001408CB3D0

struct Range_1408CA880
{
    void* pData;                            // 0x00
    void* pNext;                            // 0x08
};
struct Desc_1408CA880
{
    char aFormat[0x40];                     // 0x00
    int nWidth;                             // 0x40
    int nHeight;                            // 0x44
    int nDepth;                             // 0x48

    __forceinline Desc_1408CA880& operator=(const Desc_1408CA880& tOther)
    {
        sub_00000001408CB3D0((MemberA_1408CAEC0*)aFormat, (const MemberA_1408CAEC0*)tOther.aFormat);
        nWidth = tOther.nWidth;
        nHeight = tOther.nHeight;
        nDepth = tOther.nDepth;
        return *this;
    }
};
struct Buffer_1408CA880
{
    Range_1408CA880 tRange;                 // 0x00
    Desc_1408CA880 tDesc;                   // 0x10
};

struct Object_1408CA880
{
    char unk0x000[0x360];
    Buffer_1408CA880** ppBuffers;           // 0x360
    int nBuffers;                           // 0x368
    Ref_1408CA880* pStages;                 // 0x370
    char unk0x378[8];
    Ref_1408CA880 tStage;                   // 0x380
    Buffer_1408CA880 tCurrent;              // 0x388

    bool sub_00000001408CA880(const Ref_1408CA880& tDone, bool bFailed, bool* pbFinished);
};

// When tDone is the current stage: goes back to the first stage while there is a buffer with a successor, or else
// says the work is finished and drops the stage.
// 0x00000001408CA880
bool Object_1408CA880::sub_00000001408CA880(const Ref_1408CA880& tDone, bool bFailed, bool* pbFinished)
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
