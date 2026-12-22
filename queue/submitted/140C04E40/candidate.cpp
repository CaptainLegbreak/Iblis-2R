// Swaps two optional records: both set, through a temporary; one set, by moving it over and emptying the source.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Optional_14008B440
{
    long long nValue;
    bool bHasValue;
    ~Optional_14008B440() { bHasValue = false; }
};

struct Object_14008B440
{
    Buffer tFirst;                          // 0x00
    unsigned char pad18[0x58 - 0x18];
    Buffer tSecond;                         // 0x58
    unsigned char pad70[0xB0 - 0x70];
    Buffer tThird;                          // 0xB0
    unsigned char padC8[0xE0 - 0xC8];
    Optional_14008B440 tOptionalA;          // 0xE0
    Optional_14008B440 tOptionalB;          // 0xF0
    unsigned char pad100[0x20];             // 0x100

    Object_14008B440() {}
};
struct Record_1406AE850;
Record_1406AE850* sub_0000000140C04D00(Record_1406AE850* pThis, const Record_1406AE850* pOther);   // 0x0000000140C04D00
void sub_0000000140C04FA0(Object_14008B440* pThis, Object_14008B440* pOther);   // 0x0000000140C04FA0
void sub_000000014008B440(Object_14008B440* pThis);   // 0x000000014008B440

struct Holder_140C04E40 : Object_14008B440
{
    __forceinline Holder_140C04E40(Object_14008B440* pOther)
    {
        sub_0000000140C04D00((Record_1406AE850*)this, (const Record_1406AE850*)pOther);
    }
};

struct OptionalRecord_140C04E40
{
    char aStorage[0x120];                   // 0x000
    bool bHasValue;                         // 0x120

    Object_14008B440* Get() { return reinterpret_cast<Object_14008B440*>(aStorage); }
    __forceinline void Reset()
    {
        if (bHasValue)
            sub_000000014008B440(Get());
        bHasValue = false;
    }
    __forceinline void Take(OptionalRecord_140C04E40& tOther)
    {
        sub_0000000140C04D00((Record_1406AE850*)Get(), (const Record_1406AE850*)tOther.Get());
        bHasValue = true;
    }
};

// 0x0000000140C04E40
void sub_0000000140C04E40(OptionalRecord_140C04E40* pA, OptionalRecord_140C04E40* pB)
{
    if (pA->bHasValue && pB->bHasValue)
    {
        Holder_140C04E40 tTemp(pA->Get());
        sub_0000000140C04FA0(pA->Get(), pB->Get());
        sub_0000000140C04FA0(pB->Get(), &tTemp);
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
