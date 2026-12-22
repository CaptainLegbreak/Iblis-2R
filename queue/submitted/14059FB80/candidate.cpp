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

struct RefCount_14059FB80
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

struct WeakRef_14059FB80
{
    void* pObject;
    RefCount_14059FB80* pRef;

    WeakRef_14059FB80(WeakRef_14059FB80&& o) : pObject(o.pObject), pRef(o.pRef) { o.pRef = nullptr; }
    ~WeakRef_14059FB80()
    {
        RefCount_14059FB80* pRep = pRef;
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

struct Record_14059FB80
{
    int nValue;                         // 0x00
    Inner_14051EDB0 tName;              // 0x08
    WeakRef_14059FB80 tOwner;           // 0x60

    Record_14059FB80(Record_14059FB80&& o) : nValue(o.nValue), tName(static_cast<Inner_14051EDB0&&>(o.tName)), tOwner(static_cast<WeakRef_14059FB80&&>(o.tOwner)) {}
    Record_14059FB80& operator=(Record_14059FB80&& o)
    {
        sub_00000001405A26B0(reinterpret_cast<Holder_1405A26B0*>(this), reinterpret_cast<Holder_1405A26B0*>(&o));
        return *this;
    }
};

struct Owner_14059FB80
{
    char a00[0x38];
    Record_14059FB80* pRecords;         // 0x38
    Record_14059FB80* pEnd;             // 0x40
};

// Removes a record by moving the last one into its place and dropping the last.
// 0x000000014059FB80
void sub_000000014059FB80(Owner_14059FB80* pThis, unsigned long long nIndex)
{
    Record_14059FB80 tLast(static_cast<Record_14059FB80&&>(pThis->pEnd[-1]));
    pThis->pRecords[nIndex] = static_cast<Record_14059FB80&&>(tLast);
    pThis->pEnd[-1].~Record_14059FB80();
    --pThis->pEnd;
}
