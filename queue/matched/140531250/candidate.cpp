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

struct RefCount_140531250
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnused;
    long nRefs;
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80

    ~Inner_1404B0A80()
    {
        if ((long long)*(unsigned long long*)((char*)this + 0x10) >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct WeakRef_140531250
{
    void* pObject;
    RefCount_140531250* pRef;

    WeakRef_140531250(WeakRef_140531250&& o) : pObject(o.pObject), pRef(o.pRef) { o.pRef = nullptr; }
    ~WeakRef_140531250()
    {
        RefCount_140531250* pRep = pRef;
        if (pRep)
        {
            long nRefs = _InterlockedExchangeAdd(&pRep->nRefs, -1);
            if (nRefs - 1 == 0)
                pRep->Release();
        }
    }
};

struct Holder_140533D80;
Holder_140533D80* sub_0000000140533D80(Holder_140533D80* pThis, Holder_140533D80* pOther);   // 0x0000000140533D80

struct Record_140531250
{
    int nValue;                         // 0x00
    Inner_1404B0A80 tName;              // 0x08
    WeakRef_140531250 tOwner;           // 0x60

    Record_140531250(Record_140531250&& o) : nValue(o.nValue), tName(static_cast<Inner_1404B0A80&&>(o.tName)), tOwner(static_cast<WeakRef_140531250&&>(o.tOwner)) {}
    Record_140531250& operator=(Record_140531250&& o)
    {
        sub_0000000140533D80(reinterpret_cast<Holder_140533D80*>(this), reinterpret_cast<Holder_140533D80*>(&o));
        return *this;
    }
};

struct Owner_140531250
{
    char a00[0x38];
    Record_140531250* pRecords;         // 0x38
    Record_140531250* pEnd;             // 0x40
};

// Removes a record by moving the last one into its place and dropping the last.
// 0x0000000140531250
void sub_0000000140531250(Owner_140531250* pThis, unsigned long long nIndex)
{
    Record_140531250 tLast(static_cast<Record_140531250&&>(pThis->pEnd[-1]));
    pThis->pRecords[nIndex] = static_cast<Record_140531250&&>(tLast);
    pThis->pEnd[-1].~Record_140531250();
    --pThis->pEnd;
}
