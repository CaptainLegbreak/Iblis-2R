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

struct RefCount_140578150
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnused;
    long nRefs;
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Vector_140578150
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10, negative when the storage is not owned
    char aInline[0x40];                 // 0x18

    void Assign(Vector_140578150& other);   // 0x000000014057F120
    __forceinline Vector_140578150(Vector_140578150&& other)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x8000000000000004;
        Assign(other);
    }
    __forceinline ~Vector_140578150()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = 0;
        }
    }
};

struct WeakRef_140578150
{
    void* pObject;
    RefCount_140578150* pRef;

    WeakRef_140578150(WeakRef_140578150&& o) : pObject(o.pObject), pRef(o.pRef) { o.pRef = nullptr; }
    ~WeakRef_140578150()
    {
        RefCount_140578150* pRep = pRef;
        if (pRep)
        {
            long nRefs = _InterlockedExchangeAdd(&pRep->nRefs, -1);
            if (nRefs - 1 == 0)
                pRep->Release();
        }
    }
};

struct Holder_14057DB40;
Holder_14057DB40* sub_000000014057DB40(Holder_14057DB40* pThis, Holder_14057DB40* pOther);   // 0x000000014057DB40

struct Record_140578150
{
    Vector_140578150 tElements;         // 0x00
    WeakRef_140578150 tOwner;           // 0x58

    Record_140578150(Record_140578150&& o) : tElements(static_cast<Vector_140578150&&>(o.tElements)), tOwner(static_cast<WeakRef_140578150&&>(o.tOwner)) {}
    Record_140578150& operator=(Record_140578150&& o)
    {
        sub_000000014057DB40(reinterpret_cast<Holder_14057DB40*>(this), reinterpret_cast<Holder_14057DB40*>(&o));
        return *this;
    }
};

struct Owner_140578150
{
    char a00[0x38];
    Record_140578150* pRecords;         // 0x38
    Record_140578150* pEnd;             // 0x40
};

// Removes a record by moving the last one into its place and dropping the last.
// 0x0000000140578150
void sub_0000000140578150(Owner_140578150* pThis, unsigned long long nIndex)
{
    Record_140578150 tLast(static_cast<Record_140578150&&>(pThis->pEnd[-1]));
    pThis->pRecords[nIndex] = static_cast<Record_140578150&&>(tLast);
    pThis->pEnd[-1].~Record_140578150();
    --pThis->pEnd;
}
