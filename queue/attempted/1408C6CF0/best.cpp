#include <iso646.h>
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
    virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual bool IsSame(Shared_00000001405A5060* pOther);   // 0x28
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
struct Ref_1408C6EE0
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
    __forceinline Ref_1408C6EE0& operator=(const Ref_1408C6EE0& other)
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

struct Buffer_1408C6EE0
{
    void* pData;                            // 0x00
    void* pNext;                            // 0x08
};
// Something that reports an id.
struct IdSource_1408C6CF0
{
    virtual void Slot00();
    virtual void GetId(int* pId);   // 0x08
};

struct Obj_1408CACC0
{
    void* p00;                              // 0x00
    IdSource_1408C6CF0* pSource;            // 0x08
};
Obj_1408CACC0* sub_00000001408CACC0(Obj_1408CACC0* pThis, const Obj_1408CACC0* pOther);   // 0x00000001408CACC0

extern int g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Object_1408C6CF0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10();
    virtual bool CanSwitch(void* pContext, Obj_1408CACC0* pCurrent, const Obj_1408CACC0* pNext);   // 0x18
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual bool Start(const Obj_1408CACC0* pNext, const Ref_1408C6EE0* pStage);   // 0x58
    char unk0x008[0x380 - 0x008];
    bool bStarted;                          // 0x380
    bool bNoSource;                         // 0x381
    char unk0x382[0x430 - 0x382];
    Ref_1408C6EE0 tStage;                   // 0x430
    Obj_1408CACC0 tCurrent;                 // 0x438
    char unk0x448[0x4B0 - 0x448];
    int nId;                                // 0x4B0

    bool sub_00000001408C6CF0(void* pContext, const Obj_1408CACC0* pNext, const Ref_1408C6EE0* pStage, int nWantedId);
};

// When the id is this object's: on first use takes the next item and stage and notes whether its id source is
// missing; otherwise switches to them when allowed and the stage differs. Then starts.
// 0x00000001408C6CF0
bool Object_1408C6CF0::sub_00000001408C6CF0(void* pContext, const Obj_1408CACC0* pNext, const Ref_1408C6EE0* pStage, int nWantedId)
{
    if (nWantedId != nId)
        return false;
    Obj_1408CACC0* pCurrent;
    if (bStarted)
    {
        pNext->pSource->GetId(&nWantedId);
        int nOwnId;
        tCurrent.pSource->GetId(&nOwnId);
        if (nOwnId != nWantedId)
            return false;
        
    }
    else
        pCurrent = &tCurrent;
    
    if (!tStage.pShared)
    {
        bStarted = true;
        sub_00000001408CACC0(pCurrent, pNext);
        tStage = *pStage;
        tCurrent.pSource->GetId(&nWantedId);
        bNoSource = (g_0000000141DCC0C4 == nWantedId ? tCurrent.pSource : nullptr) == nullptr;
        return Start(pNext, pStage);
    }
    if (tStage.pShared != pStage->pShared and (!CanSwitch(pContext, pCurrent, pNext) or !tStage.pShared->IsSame(pStage->pShared)))
        return false;
    return Start(pNext, pStage);
}
