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
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

class RefCount_140097000
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct SharedPtr_140097000;
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_140097000* pRep;               // 0x08

    __forceinline SharedPtr_140097000(SharedPtr_140097000&& t)
    {
        pObject = t.pObject;
        t.pObject = nullptr;
        pRep = t.pRep;
        t.pRep = nullptr;
    }
    __forceinline SharedPtr_140097000& operator=(SharedPtr_140097000&& t) { return *sub_0000000140097000(this, &t); }
    __forceinline ~SharedPtr_140097000()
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

struct SharedPointer_14057E510;
SharedPointer_14057E510* sub_000000014057E510(SharedPointer_14057E510* pThis, SharedPointer_14057E510* pOther);   // 0x000000014057E510
struct SharedPointer_14057E510
{
    SharedObject* pShared;         // +0x00

    __forceinline SharedPointer_14057E510(SharedPointer_14057E510&& t)
    {
        pShared = t.pShared;
        t.pShared = nullptr;
    }
    __forceinline SharedPointer_14057E510& operator=(SharedPointer_14057E510&& t) { return *sub_000000014057E510(this, &t); }
    __forceinline ~SharedPointer_14057E510()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
};

struct Key_1405A0170
{
    void* a;
    unsigned long long b;
};
struct Entry_1405A0170
{
    Key_1405A0170 tKey;                     // 0x00
    int nValue;                             // 0x10
    void* pValue;                           // 0x18
    SharedPtr_140097000 tShared;            // 0x20
    SharedPointer_14057E510 tPointer;       // 0x30

};

struct Table_1405A0170
{
    char pad00[0x38];
    Entry_1405A0170* pEntries;              // 0x38

    void sub_00000001405A0170(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries.
// 0x00000001405A0170
void Table_1405A0170::sub_00000001405A0170(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1405A0170& tSecond = pEntries[nSecond];
    Entry_1405A0170& tFirst = pEntries[nFirst];
    Entry_1405A0170 tTemp(static_cast<Entry_1405A0170&&>(tFirst));
    tFirst = static_cast<Entry_1405A0170&&>(tSecond);
    tSecond = static_cast<Entry_1405A0170&&>(tTemp);
}
