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
struct Ref_140937A30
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
    __forceinline Ref_140937A30& operator=(const Ref_140937A30& other)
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
};

// What an owner id is read from.
struct Source_140937A30
{
    virtual void Slot0();
    virtual unsigned int* GetId(unsigned int* pId);
};
struct Obj_14093C530
{
    void* pUnk0x00;
    Source_140937A30* pSource;              // 0x08
};
Obj_14093C530* sub_000000014093C530(Obj_14093C530* pThis, const Obj_14093C530* pOther);   // 0x000000014093C530

struct Stage_140937A30 : Shared_0000000140614050
{
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool Merge(Shared_0000000140614050* pOther);
};

extern int g_0000000141EBB498;   // 0x0000000141EBB498

struct Object_140937A30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool CanReplace(void* pContext, const Obj_14093C530* pCurrent, const Obj_14093C530* pInput);   // slot 3
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void OnStart(const Obj_14093C530* pInput, const Ref_140937A30& tStage);   // slot 11

    char unk0x008[0x1D8];
    bool bStarted;                          // 0x1E0
    bool bNoOwner;                          // 0x1E1
    char unk0x1E2[0xAE];
    Ref_140937A30 tStage;                   // 0x290
    Obj_14093C530 tCurrent;                 // 0x298
    char unk0x2A8[0x68];
    int nPhase;                             // 0x310

    bool Start(void* pContext, const Obj_14093C530* pInput, const Ref_140937A30& tNew, int nWantedPhase);
};

inline unsigned int GetOwnerId_140937A30(const Obj_14093C530* pInput)
{
    unsigned int nId;
    pInput->pSource->GetId(&nId);
    return nId;
}

// Takes tNew as the stage for pInput when the phase is right and, once started, the owner is the same; a stage
// already there is replaced or merged into.
// 0x0000000140937810
bool Object_140937A30::Start(void* pContext, const Obj_14093C530* pInput, const Ref_140937A30& tNew, int nWantedPhase)
{
    if (nWantedPhase != nPhase)
        return false;
    if (bStarted)
    {
        unsigned int nNew = GetOwnerId_140937A30(pInput);
        if (GetOwnerId_140937A30(&tCurrent) != nNew)
            return false;
    }
    if (!tStage.pShared)
    {
        bStarted = true;
        sub_000000014093C530(&tCurrent, pInput);
        tStage = tNew;
        bNoOwner = (g_0000000141EBB498 == GetOwnerId_140937A30(&tCurrent) ? tCurrent.pSource : nullptr) == nullptr;
        OnStart(pInput, tNew);
        return true;
    }
    if (tStage.pShared == tNew.pShared)
        return true;
    if (CanReplace(pContext, &tCurrent, pInput) && ((Stage_140937A30*)tStage.pShared)->Merge(tNew.pShared))
        return true;
    return false;
}
