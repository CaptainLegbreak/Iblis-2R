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

struct RefCount_140509740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnused;
    long nRefs;
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Vector_140509740
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10, negative when the storage is not owned
    char aInline[0x40];                 // 0x18

    void Assign(Vector_140509740& other);   // 0x0000000140510710
    __forceinline Vector_140509740(Vector_140509740&& other)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x8000000000000004;
        Assign(other);
    }
    __forceinline ~Vector_140509740()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = 0;
        }
    }
};

struct WeakRef_140509740
{
    void* pObject;
    RefCount_140509740* pRef;

    WeakRef_140509740(WeakRef_140509740&& o) : pObject(o.pObject), pRef(o.pRef) { o.pRef = nullptr; }
    ~WeakRef_140509740()
    {
        RefCount_140509740* pRep = pRef;
        if (pRep)
        {
            long nRefs = _InterlockedExchangeAdd(&pRep->nRefs, -1);
            if (nRefs - 1 == 0)
                pRep->Release();
        }
    }
};

struct Object_14050F130;
Object_14050F130* sub_000000014050F130(Object_14050F130* pThis, Object_14050F130* pOther);   // 0x000000014050F130

struct Record_140509740
{
    Vector_140509740 tElements;         // 0x00
    WeakRef_140509740 tOwner;           // 0x58

    Record_140509740(Record_140509740&& o) : tElements(static_cast<Vector_140509740&&>(o.tElements)), tOwner(static_cast<WeakRef_140509740&&>(o.tOwner)) {}
    Record_140509740& operator=(Record_140509740&& o)
    {
        sub_000000014050F130(reinterpret_cast<Object_14050F130*>(this), reinterpret_cast<Object_14050F130*>(&o));
        return *this;
    }
};

struct Owner_140509740
{
    char a00[0x38];
    Record_140509740* pRecords;         // 0x38
    Record_140509740* pEnd;             // 0x40
};

// Removes a record by moving the last one into its place and dropping the last.
// 0x0000000140509740
void sub_0000000140509740(Owner_140509740* pThis, unsigned long long nIndex)
{
    Record_140509740 tLast(static_cast<Record_140509740&&>(pThis->pEnd[-1]));
    pThis->pRecords[nIndex] = static_cast<Record_140509740&&>(tLast);
    pThis->pEnd[-1].~Record_140509740();
    --pThis->pEnd;
}
