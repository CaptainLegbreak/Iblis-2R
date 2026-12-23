// Builds a temporary bound object, creates the target object through the factory and releases the temporary references.

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Storage_1400781C0
{
    unsigned long long aWords[5];
};

struct Target_14005F1C0
{
    virtual void Destroy(int nFlags);   // 0x00
};

struct RefCounted_14134E230
{
    virtual void Slot0();               // 0x00
    virtual void Slot1();               // 0x08
    virtual void Destroy();             // 0x10
    virtual void DeleteThis();          // 0x18

    long volatile nUses;                // 0x08
    long volatile nWeaks;               // 0x0C
};

struct Result_14134E230
{
    void* p0;                           // 0x00
    RefCounted_14134E230* p1;           // 0x08
};

struct Bound_14134E230
{
    Storage_1400781C0 tStorage;         // 0x00
    void* pField28;                     // 0x28
    void* pField30;                     // 0x30
};

struct Context_14134E230
{
    char pad00[0x08];
    void* pOther08;                     // 0x08
    void* pField10;                     // 0x10
    char pad18[0x40 - 0x18];
    int nField40;                       // 0x40
    int nPad44;                         // 0x44
    char tField48[1];                   // 0x48
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
void* sub_000000014134DDA0(Result_14134E230* pOut, void* p1, void* p2, void* p3, void* p4, void* p5);   // 0x000000014134DDA0
struct SharedPtr_140548190;
const SharedPtr_140548190* sub_000000014134D510(void* pTable, void* pKey);   // 0x000000014134D510
struct SharedPtr_140097000;
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000

// 0x000000014134E230
void sub_000000014134E230(Context_14134E230* pThis, void* pUnused1, void* pUnused2)
{
    void* pOther = pThis->pOther08;
    Bound_14134E230 tBound;
    tBound.tStorage.aWords[0] = 1;
    sub_00000001400781C0(&tBound.tStorage, reinterpret_cast<Storage_1400781C0*>(pThis->tField48));
    tBound.pField28 = pThis->pField10;
    tBound.pField30 = pOther;

    int nField40 = pThis->nField40;
    Result_14134E230 tResult;
    Result_14134E230* pResult = reinterpret_cast<Result_14134E230*>(sub_000000014134DDA0(&tResult, reinterpret_cast<char*>(pThis) + 0x18, &pThis->nField40, &nField40, &tBound, reinterpret_cast<char*>(pOther) + 0x78));
    void* pOtherAfter = pThis->pOther08;
    sub_0000000140097000((SharedPtr_140097000*)sub_000000014134D510(reinterpret_cast<char*>(pOtherAfter) + 0x108, &pThis->pField10), (SharedPtr_140097000*)pResult);

    RefCounted_14134E230* pRef = tResult.p1;
    if (pRef && _InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
    {
        pRef->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRef->DeleteThis();
    }

    unsigned long long nTag = tBound.tStorage.aWords[0];
    Target_14005F1C0* pTarget = (nTag & 1) ? reinterpret_cast<Target_14005F1C0*>(nTag & ~1ull) : reinterpret_cast<Target_14005F1C0*>(&tBound.tStorage);
    if (pTarget)
    {
        pTarget->Destroy(0);
        sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(&tBound.tStorage));
    }
}
