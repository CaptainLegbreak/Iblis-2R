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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_140509880
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnused;
    long nRefs;
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Vector_140509880
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10, negative when the storage is not owned
    char aInline[0x40];                 // 0x18

    void Assign(Vector_140509880& other);   // 0x0000000140510710
    __forceinline Vector_140509880(Vector_140509880&& other)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x8000000000000004;
        Assign(other);
    }
    __forceinline void Take(Vector_140509880& other)
    {
        if (this != &other)
        {
            if (nCapacity >= 0)
            {
                void* p = pData;
                sub_0000000140B3AC60()->Free(p);
                pData = 0;
            }
            Assign(other);
        }
    }
    __forceinline ~Vector_140509880()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = 0;
        }
    }
};

inline void Drop(RefCount_140509880* p)
{
    const long nRefs = _InterlockedExchangeAdd(&p->nRefs, -1);
    if (nRefs - 1 == 0)
        p->Release();
}

struct WeakRef_140509880
{
    void* pObject;
    RefCount_140509880* pRef;

    WeakRef_140509880(WeakRef_140509880&& o) : pObject(o.pObject), pRef(o.pRef) { o.pRef = nullptr; }
    ~WeakRef_140509880()
    {
        if (pRef)
            Drop(pRef);
    }
    WeakRef_140509880& operator=(WeakRef_140509880&& o)
    {
        RefCount_140509880* pOld = pRef;
        void* pNewObject = o.pObject;
        RefCount_140509880* pNew = o.pRef;
        o.pRef = nullptr;
        pObject = pNewObject;
        pRef = pNew;
        if (pOld)
            Drop(pOld);
        return *this;
    }
};

struct Object_14050F130;
Object_14050F130* sub_000000014050F130(Object_14050F130* pThis, Object_14050F130* pOther);   // 0x000000014050F130

struct Record_140509880
{
    Vector_140509880 tElements;         // 0x00
    WeakRef_140509880 tOwner;           // 0x58

    Record_140509880(Record_140509880&& o) : tElements(static_cast<Vector_140509880&&>(o.tElements)), tOwner(static_cast<WeakRef_140509880&&>(o.tOwner)) {}
    Record_140509880& operator=(Record_140509880&& o)
    {
        sub_000000014050F130(reinterpret_cast<Object_14050F130*>(this), reinterpret_cast<Object_14050F130*>(&o));
        return *this;
    }
};

inline void MoveInto(Record_140509880& tTarget, Record_140509880&& o)
{
    tTarget.tElements.Take(o.tElements);
    tTarget.tOwner = static_cast<WeakRef_140509880&&>(o.tOwner);
}

inline void Swap(Record_140509880& tFirst, Record_140509880& tSecond)
{
    Record_140509880 tHeld(static_cast<Record_140509880&&>(tFirst));
    tFirst = static_cast<Record_140509880&&>(tSecond);
    MoveInto(tSecond, static_cast<Record_140509880&&>(tHeld));
}

struct Owner_140509880
{
    char a00[0x38];
    Record_140509880* pRecords;         // 0x38
    Record_140509880* pEnd;             // 0x40
};

// Swaps two records.
// 0x0000000140509880
void sub_0000000140509880(Owner_140509880* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_140509880& tFirst = pThis->pRecords[nFirst];
    Record_140509880& tSecond = pThis->pRecords[nSecond];
    Swap(tFirst, tSecond);
}
