// Swaps two optional records: both set, through a temporary; one set, by moving it over and emptying the source.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Optional_140481200
{
    long long nValue;
    bool bHasValue;
    ~Optional_140481200() { bHasValue = false; }
};

struct Object_140481200
{
    Buffer tFirst;                          // 0x00
    unsigned char pad18[0x58 - 0x18];
    Buffer tSecond;                         // 0x58
    unsigned char pad70[0xB0 - 0x70];
    Buffer tThird;                          // 0xB0
    unsigned char padC8[0xE0 - 0xC8];
    Optional_140481200 tOptionalA;          // 0xE0
    Optional_140481200 tOptionalB;          // 0xF0
    unsigned char pad100[0x20];             // 0x100

    Object_140481200() {}
};
struct Record_14063F090;
Record_14063F090* sub_0000000140B8A690(Record_14063F090* pThis, const Record_14063F090* pOther);   // 0x0000000140B8A690
void sub_0000000140B8A8E0(Object_140481200* pThis, Object_140481200* pOther);   // 0x0000000140B8A8E0
void sub_0000000140481200(Object_140481200* pThis);   // 0x0000000140481200

struct Holder_140B8A790 : Object_140481200
{
    __forceinline Holder_140B8A790(Object_140481200* pOther)
    {
        sub_0000000140B8A690((Record_14063F090*)this, (const Record_14063F090*)pOther);
    }
};

struct OptionalRecord_140B8A790
{
    char aStorage[0x120];                   // 0x000
    bool bHasValue;                         // 0x120

    Object_140481200* Get() { return reinterpret_cast<Object_140481200*>(aStorage); }
    __forceinline void Reset()
    {
        if (bHasValue)
            sub_0000000140481200(Get());
        bHasValue = false;
    }
    __forceinline void Take(OptionalRecord_140B8A790& tOther)
    {
        sub_0000000140B8A690((Record_14063F090*)Get(), (const Record_14063F090*)tOther.Get());
        bHasValue = true;
    }
};

// 0x0000000140B8A790
void sub_0000000140B8A790(OptionalRecord_140B8A790* pA, OptionalRecord_140B8A790* pB)
{
    if (pA->bHasValue && pB->bHasValue)
    {
        Holder_140B8A790 tTemp(pA->Get());
        sub_0000000140B8A8E0(pA->Get(), pB->Get());
        sub_0000000140B8A8E0(pB->Get(), &tTemp);
    }
    else if (pA->bHasValue)
    {
        pB->Take(*pA);
        pA->Reset();
    }
    else if (pB->bHasValue)
    {
        pA->Take(*pB);
        pB->Reset();
    }
}
