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
struct Ref_1408CA280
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
    __forceinline Ref_1408CA280& operator=(const Ref_1408CA280& other)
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

struct Buffer_1408CA280
{
    void* pData;                            // 0x00
    void* pNext;                            // 0x08
};
struct Obj_1408CB060;
Obj_1408CB060* sub_00000001408CB060(Obj_1408CB060* pThis, const Obj_1408CB060* pOther);   // 0x00000001408CB060

struct Object_1408CA280
{
    char unk0x000[0x270];
    Buffer_1408CA280** ppBuffers;           // 0x270
    int nBuffers;                           // 0x278
    Ref_1408CA280* pStages;                 // 0x280
    char unk0x288[8];
    Ref_1408CA280 tStage;                   // 0x290
    char tCurrent[0x10];                    // 0x298

    bool sub_00000001408CA280(const Ref_1408CA280& tDone, bool bFailed, bool* pbFinished);
};

// When tDone is the current stage: goes back to the first stage while there is a buffer with a successor, or else
// says the work is finished and drops the stage.
// 0x00000001408CA280
bool Object_1408CA280::sub_00000001408CA280(const Ref_1408CA280& tDone, bool bFailed, bool* pbFinished)
{
    if (tDone.pShared == tStage.pShared)
    {
        if (!bFailed && nBuffers && ppBuffers[0]->pNext)
        {
            tStage = pStages[0];
            sub_00000001408CB060((Obj_1408CB060*)tCurrent, (const Obj_1408CB060*)ppBuffers[0]);
            return true;
        }
        *pbFinished = true;
        tStage.Reset();
        return true;
    }
    return false;
}
