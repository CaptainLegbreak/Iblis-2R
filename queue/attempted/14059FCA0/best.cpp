extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_14059FCA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnused;
    long nRefs;
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0

    ~Inner_14051EDB0()
    {
        if ((long long)*(unsigned long long*)((char*)this + 0x10) >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct WeakRef_14059FCA0
{
    void* pObject;
    RefCount_14059FCA0* pRef;

    WeakRef_14059FCA0(WeakRef_14059FCA0&& o) : pObject(o.pObject), pRef(o.pRef) { o.pRef = nullptr; }
    ~WeakRef_14059FCA0()
    {
        RefCount_14059FCA0* pRep = pRef;
        if (pRep)
        {
            long nRefs = _InterlockedExchangeAdd(&pRep->nRefs, -1);
            if (nRefs - 1 == 0)
                pRep->Release();
        }
    }
};

struct Holder_1405A26B0;
Holder_1405A26B0* sub_00000001405A26B0(Holder_1405A26B0* pThis, Holder_1405A26B0* pOther);   // 0x00000001405A26B0
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Record_14059FCA0
{
    int nValue;                         // 0x00
    Inner_14051EDB0 tName;              // 0x08
    WeakRef_14059FCA0 tOwner;           // 0x60

    Record_14059FCA0(Record_14059FCA0&& o) : nValue(o.nValue), tName(static_cast<Inner_14051EDB0&&>(o.tName)), tOwner(static_cast<WeakRef_14059FCA0&&>(o.tOwner)) {}
    Record_14059FCA0& operator=(Record_14059FCA0&& o)
    {
        sub_00000001405A26B0(reinterpret_cast<Holder_1405A26B0*>(this), reinterpret_cast<Holder_1405A26B0*>(&o));
        return *this;
    }
    // The same move assignment inlined (0x1405A26B0's body).
    void MoveFrom(Record_14059FCA0& o)
    {
        nValue = o.nValue;
        reinterpret_cast<String_140088E90*>(&tName)->MoveFrom(reinterpret_cast<String_140088E90&>(o.tName));
        RefCount_14059FCA0* pRef = o.tOwner.pRef;
        void* pObject = o.tOwner.pObject;
        o.tOwner.pRef = nullptr;
        RefCount_14059FCA0* pOld = tOwner.pRef;
        tOwner.pObject = pObject;
        tOwner.pRef = pRef;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            pOld->Release();
    }
};

struct Owner_14059FCA0
{
    char a00[0x38];
    Record_14059FCA0* pRecords;         // 0x38
    Record_14059FCA0* pEnd;             // 0x40
};

// Swaps two records through a temporary.
// 0x000000014059FCA0
void sub_000000014059FCA0(Owner_14059FCA0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_14059FCA0* pFirst = pThis->pRecords + nFirst;
    Record_14059FCA0* pSecond = pThis->pRecords + nSecond;
    Record_14059FCA0 tTemp(static_cast<Record_14059FCA0&&>(*pFirst));
    *pFirst = static_cast<Record_14059FCA0&&>(*pSecond);
    pSecond->MoveFrom(tTemp);
}
