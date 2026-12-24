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
struct Ref_1408C61C0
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
    __forceinline Ref_1408C61C0& operator=(const Ref_1408C61C0& other)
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
};

// What an owner id is read from.
struct Source_1408C61C0
{
    virtual void Slot0();
    virtual unsigned int* GetId(unsigned int* pId);
};
struct Obj_1408CACC0
{
    void* pUnk0x00;
    Source_1408C61C0* pSource;              // 0x08
};
Obj_1408CACC0* sub_00000001408CACC0(Obj_1408CACC0* pThis, const Obj_1408CACC0* pOther);   // 0x00000001408CACC0

struct Stage_1408C61C0 : Shared_00000001405A5060
{
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool Merge(Shared_00000001405A5060* pOther);
};

extern int g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Object_1408C61C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool CanReplace(void* pContext, const Obj_1408CACC0* pCurrent, const Obj_1408CACC0* pInput);   // slot 3
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void OnStart(const Obj_1408CACC0* pInput, const Ref_1408C61C0& tStage);   // slot 11

    char unk0x008[0x1D8];
    bool bStarted;                          // 0x1E0
    bool bNoOwner;                          // 0x1E1
    char unk0x1E2[0xAE];
    Ref_1408C61C0 tStage;                   // 0x290
    Obj_1408CACC0 tCurrent;                 // 0x298
    char unk0x2A8[0x68];
    int nPhase;                             // 0x310

    bool Start(void* pContext, const Obj_1408CACC0* pInput, const Ref_1408C61C0& tNew, int nWantedPhase);
};

inline unsigned int GetOwnerId_1408C61C0(const Obj_1408CACC0* pInput)
{
    unsigned int nId;
    pInput->pSource->GetId(&nId);
    return nId;
}

// Takes tNew as the stage for pInput when the phase is right and, once started, the owner is the same; a stage
// already there is replaced or merged into.
// 0x00000001408C5FA0
bool Object_1408C61C0::Start(void* pContext, const Obj_1408CACC0* pInput, const Ref_1408C61C0& tNew, int nWantedPhase)
{
    if (nWantedPhase != nPhase)
        return false;
    if (bStarted)
    {
        unsigned int nNew = GetOwnerId_1408C61C0(pInput);
        if (GetOwnerId_1408C61C0(&tCurrent) != nNew)
            return false;
    }
    if (!tStage.pShared)
    {
        bStarted = true;
        sub_00000001408CACC0(&tCurrent, pInput);
        tStage = tNew;
        bNoOwner = (g_0000000141DCC0C4 == GetOwnerId_1408C61C0(&tCurrent) ? tCurrent.pSource : nullptr) == nullptr;
        OnStart(pInput, tNew);
        return true;
    }
    if (tStage.pShared == tNew.pShared)
        return true;
    if (CanReplace(pContext, &tCurrent, pInput) && ((Stage_1408C61C0*)tStage.pShared)->Merge(tNew.pShared))
        return true;
    return false;
}
