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

struct RefCount_140578290
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnused;
    long nRefs;
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Vector_140578290
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10, negative when the storage is not owned
    char aInline[0x40];                 // 0x18

    void Assign(Vector_140578290& other);   // 0x000000014057F120
    __forceinline Vector_140578290(Vector_140578290&& other)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x8000000000000004;
        Assign(other);
    }
    __forceinline void Take(Vector_140578290& other)
    {
        if (this != &other)
        {
            if (nCapacity >= 0)
            {
                void* p = pData;
                sub_0000000140BB4BD0()->Free(p);
                pData = 0;
            }
            Assign(other);
        }
    }
    __forceinline ~Vector_140578290()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = 0;
        }
    }
};

inline void Drop(RefCount_140578290* p)
{
    const long nRefs = _InterlockedExchangeAdd(&p->nRefs, -1);
    if (nRefs - 1 == 0)
        p->Release();
}

struct WeakRef_140578290
{
    void* pObject;
    RefCount_140578290* pRef;

    WeakRef_140578290(WeakRef_140578290&& o) : pObject(o.pObject), pRef(o.pRef) { o.pRef = nullptr; }
    ~WeakRef_140578290()
    {
        if (pRef)
            Drop(pRef);
    }
    WeakRef_140578290& operator=(WeakRef_140578290&& o)
    {
        RefCount_140578290* pOld = pRef;
        void* pNewObject = o.pObject;
        RefCount_140578290* pNew = o.pRef;
        o.pRef = nullptr;
        pObject = pNewObject;
        pRef = pNew;
        if (pOld)
            Drop(pOld);
        return *this;
    }
};

struct Holder_14057DB40;
Holder_14057DB40* sub_000000014057DB40(Holder_14057DB40* pThis, Holder_14057DB40* pOther);   // 0x000000014057DB40

struct Record_140578290
{
    Vector_140578290 tElements;         // 0x00
    WeakRef_140578290 tOwner;           // 0x58

    Record_140578290(Record_140578290&& o) : tElements(static_cast<Vector_140578290&&>(o.tElements)), tOwner(static_cast<WeakRef_140578290&&>(o.tOwner)) {}
    Record_140578290& operator=(Record_140578290&& o)
    {
        sub_000000014057DB40(reinterpret_cast<Holder_14057DB40*>(this), reinterpret_cast<Holder_14057DB40*>(&o));
        return *this;
    }
};

inline void MoveInto(Record_140578290& tTarget, Record_140578290&& o)
{
    tTarget.tElements.Take(o.tElements);
    tTarget.tOwner = static_cast<WeakRef_140578290&&>(o.tOwner);
}

inline void Swap(Record_140578290& tFirst, Record_140578290& tSecond)
{
    Record_140578290 tHeld(static_cast<Record_140578290&&>(tFirst));
    tFirst = static_cast<Record_140578290&&>(tSecond);
    MoveInto(tSecond, static_cast<Record_140578290&&>(tHeld));
}

struct Owner_140578290
{
    char a00[0x38];
    Record_140578290* pRecords;         // 0x38
    Record_140578290* pEnd;             // 0x40
};

// Swaps two records.
// 0x0000000140578290
void sub_0000000140578290(Owner_140578290* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_140578290& tFirst = pThis->pRecords[nFirst];
    Record_140578290& tSecond = pThis->pRecords[nSecond];
    Swap(tFirst, tSecond);
}
