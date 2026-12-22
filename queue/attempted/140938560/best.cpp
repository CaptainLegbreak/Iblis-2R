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
    virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual bool IsSame(Shared_0000000140614050* pOther);   // 0x28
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
struct Ref_140938750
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
    __forceinline Ref_140938750& operator=(const Ref_140938750& other)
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

struct Buffer_140938750
{
    void* pData;                            // 0x00
    void* pNext;                            // 0x08
};
// Something that reports an id.
struct IdSource_140938560
{
    virtual void Slot00();
    virtual void GetId(int* pId);   // 0x08
};

struct Obj_14093C530
{
    void* p00;                              // 0x00
    IdSource_140938560* pSource;            // 0x08
};
Obj_14093C530* sub_000000014093C530(Obj_14093C530* pThis, const Obj_14093C530* pOther);   // 0x000000014093C530

extern int g_0000000141EBB498;   // 0x0000000141EBB498

struct Object_140938560
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10();
    virtual bool CanSwitch(void* pContext, Obj_14093C530* pCurrent, const Obj_14093C530* pNext);   // 0x18
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual bool Start(const Obj_14093C530* pNext, const Ref_140938750* pStage);   // 0x58
    char unk0x008[0x380 - 0x008];
    bool bStarted;                          // 0x380
    bool bNoSource;                         // 0x381
    char unk0x382[0x430 - 0x382];
    Ref_140938750 tStage;                   // 0x430
    Obj_14093C530 tCurrent;                 // 0x438
    char unk0x448[0x4B0 - 0x448];
    int nId;                                // 0x4B0

    bool sub_0000000140938560(void* pContext, const Obj_14093C530* pNext, const Ref_140938750* pStage, int nWantedId);
};

// When the id is this object's: on first use takes the next item and stage and notes whether its id source is
// missing; otherwise switches to them when allowed and the stage differs. Then starts.
// 0x0000000140938560
bool Object_140938560::sub_0000000140938560(void* pContext, const Obj_14093C530* pNext, const Ref_140938750* pStage, int nWantedId)
{
    if (nWantedId != nId)
        return false;
    if (bStarted)
    {
        pNext->pSource->GetId(&nWantedId);
        int nOwnId;
        tCurrent.pSource->GetId(&nOwnId);
        if (nOwnId != nWantedId)
            return false;
    }
    if (!tStage.pShared)
    {
        bStarted = true;
        sub_000000014093C530(&tCurrent, pNext);
        tStage = *pStage;
        tCurrent.pSource->GetId(&nWantedId);
        bNoSource = (nWantedId == g_0000000141EBB498 ? tCurrent.pSource : nullptr) == nullptr;
        return Start(pNext, pStage);
    }
    if (tStage.pShared != pStage->pShared && (!CanSwitch(pContext, &tCurrent, pNext) || !tStage.pShared->IsSame(pStage->pShared)))
        return false;
    return Start(pNext, pStage);
}
