extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)
#pragma intrinsic(_InterlockedExchangeAdd)

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};
struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

class RefCount_1400869B0
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08

    __forceinline SharedPtr_1400869B0(SharedPtr_1400869B0&& t)
    {
        pObject = t.pObject;
        t.pObject = nullptr;
        pRep = t.pRep;
        t.pRep = nullptr;
    }
    __forceinline SharedPtr_1400869B0& operator=(SharedPtr_1400869B0&& t) { return *sub_00000001400869B0(this, &t); }
    __forceinline ~SharedPtr_1400869B0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nCount = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nCount - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct SharedPointer_14050FB00;
__declspec(noalias) SharedPointer_14050FB00* sub_000000014050FB00(SharedPointer_14050FB00* pThis, SharedPointer_14050FB00* pOther);   // 0x000000014050FB00
struct SharedPointer_14050FB00
{
    SharedObject* pShared;         // +0x00

    __forceinline SharedPointer_14050FB00(SharedPointer_14050FB00&& t)
    {
        pShared = t.pShared;
        t.pShared = nullptr;
    }
    __forceinline SharedPointer_14050FB00& operator=(SharedPointer_14050FB00&& t) { return *sub_000000014050FB00(this, &t); }
    __forceinline ~SharedPointer_14050FB00()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pShared);
        }
    }
};

struct Key_140531840
{
    void* a;
    unsigned long long b;
};
struct Entry_140531840
{
    Key_140531840 tKey;                     // 0x00
    int nValue;                             // 0x10
    void* pValue;                           // 0x18
    SharedPtr_1400869B0 tShared;            // 0x20
    SharedPointer_14050FB00 tPointer;       // 0x30

};

struct Table_140531840
{
    char pad00[0x38];
    Entry_140531840* pEntries;              // 0x38

    void sub_0000000140531840(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries.
// 0x0000000140531840
void Table_140531840::sub_0000000140531840(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140531840& tSecond = pEntries[nSecond];
    Entry_140531840& tFirst = pEntries[nFirst];
    Entry_140531840 tTemp(static_cast<Entry_140531840&&>(tFirst));
    tFirst = static_cast<Entry_140531840&&>(tSecond);
    tSecond = static_cast<Entry_140531840&&>(tTemp);
}
