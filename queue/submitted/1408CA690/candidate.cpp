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
    virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool IsCompatible(const Shared_00000001405A5060* pOther);   // 0x28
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
struct Ref_1408CA690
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
    __forceinline Ref_1408CA690& operator=(const Ref_1408CA690& other)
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

struct MemberA_1408CAEC0;
void sub_00000001408CB3D0(MemberA_1408CAEC0* pThis, const MemberA_1408CAEC0* pOther);   // 0x00000001408CB3D0

struct sub_0000000140E88A70_Value
{
    int nValue;
};
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4
struct Layer_1408CA690
{
    virtual void Slot0();
    virtual sub_0000000140E88A70_Value* GetClassId(sub_0000000140E88A70_Value* pResult);   // 0x08
};
struct Range_1408CA690
{
    void* pData;                            // 0x00
    Layer_1408CA690* pLayer;                // 0x08
};
struct Desc_1408CA690
{
    char aFormat[0x40];                     // 0x00
    int nWidth;                             // 0x40
    int nHeight;                            // 0x44
    int nDepth;                             // 0x48

    __forceinline Desc_1408CA690& operator=(const Desc_1408CA690& tOther)
    {
        sub_00000001408CB3D0((MemberA_1408CAEC0*)aFormat, (const MemberA_1408CAEC0*)tOther.aFormat);
        nWidth = tOther.nWidth;
        nHeight = tOther.nHeight;
        nDepth = tOther.nDepth;
        return *this;
    }
};
struct Request_1408CA690
{
    Range_1408CA690 tRange;                 // 0x00
    Desc_1408CA690 tDesc;                   // 0x10
};
inline bool SameClass(const Request_1408CA690& tLeft, const Request_1408CA690& tRight)
{
    sub_0000000140E88A70_Value tLeftId;
    tLeft.tRange.pLayer->GetClassId(&tLeftId);
    sub_0000000140E88A70_Value tRightId;
    tRight.tRange.pLayer->GetClassId(&tRightId);
    return tRightId.nValue == tLeftId.nValue;
}
inline Layer_1408CA690* AsBase(Layer_1408CA690* const& pLayer) { sub_0000000140E88A70_Value tId; pLayer->GetClassId(&tId); return g_0000000141DCC0C4.nValue == tId.nValue ? pLayer : nullptr; }
struct Batch_1408CA690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool AreCompatible(void* pContext, const Request_1408CA690& tCurrent, const Request_1408CA690& tNew);   // 0x18
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void SlotA();
    virtual bool Insert(const Request_1408CA690& tRequest, const Ref_1408CA690& tStage);   // 0x58

    char pad008[0x2C8];
    bool bInitialized;                      // 0x2D0
    bool bPlain;                            // 0x2D1
    char pad2D2[0xAE];
    Ref_1408CA690 tStage;                   // 0x380
    Request_1408CA690 tCurrent;             // 0x388
    int nView;                              // 0x3E8

    bool InsertIfCompatible(void* pContext, const Request_1408CA690& tRequest, const Ref_1408CA690& tNewStage, int nForView);   // 0x00000001408CA690
};

// Puts a draw request into the batch when it has the class and the material of those in it; false when it does not fit.
// 0x00000001408CA690
bool Batch_1408CA690::InsertIfCompatible(void* pContext, const Request_1408CA690& tRequest, const Ref_1408CA690& tNewStage, int nForView)
{
    Request_1408CA690* const pCurrent = &tCurrent;
    if (nForView != nView)
        return false;
    if (!(bInitialized ? SameClass(tRequest, tCurrent) : true))
        return false;
    if (!tStage.pShared)
    {
        bInitialized = true;
        tCurrent = tRequest;
        tStage = tNewStage;
        bPlain = AsBase(tCurrent.tRange.pLayer) == nullptr;
        return Insert(tRequest, tNewStage);
    }
    if (tStage.pShared != tNewStage.pShared)
    {
        if (!AreCompatible(pContext, tCurrent, tRequest))
            return false;
        if (!tStage.pShared->IsCompatible(tNewStage.pShared))
            return false;
    }
    return Insert(tRequest, tNewStage);
}
