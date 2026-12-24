// Swaps two components of an EnTT storage: a head, three members and a small vector of records.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Record_140548680
{
    char aData[0xC0];
};
void sub_0000000140548680(Record_140548680* pFirst, Record_140548680* pLast);   // 0x0000000140548680
struct Object_1405341C0;
void sub_00000001405341C0(Object_1405341C0* pObject);   // 0x00000001405341C0
struct Array_14047DF50;
void sub_000000014047DF50(Array_14047DF50* pThis);   // 0x000000014047DF50

struct Array_140534850
{
    char tHead[0x18];               // 0x000
    char tFirst[0x128];             // 0x018
    char tSecond[0x128];            // 0x140
    char tThird[0x128];             // 0x268
    Record_140548680* pRecords;     // 0x390
    unsigned long long nRecords;    // 0x398
    long long nCapacity;            // 0x3A0, negative when the storage is not owned
    char aInline[0x6B0 - 0x3A8];    // 0x3A8

    Array_140534850(Array_140534850&& other) noexcept;   // 0x0000000140533F00
    __forceinline ~Array_140534850()
    {
        sub_0000000140548680(pRecords, pRecords + nRecords);
        if (nCapacity >= 0)
        {
            void* p = pRecords;
            sub_0000000140B3AC60()->Free(p);
            pRecords = 0;
        }
        sub_00000001405341C0(reinterpret_cast<Object_1405341C0*>(tThird));
        sub_00000001405341C0(reinterpret_cast<Object_1405341C0*>(tSecond));
        sub_00000001405341C0(reinterpret_cast<Object_1405341C0*>(tFirst));
        sub_000000014047DF50(reinterpret_cast<Array_14047DF50*>(tHead));
    }
};

Array_140534850* sub_00000001405340C0(Array_140534850* pThis, Array_140534850* pOther);   // 0x00000001405340C0

struct Pool_140531F80
{
    char unk0x00[0x38];
    Array_140534850* pElements;                // 0x38
};

// 0x0000000140531F80
void sub_0000000140531F80(Pool_140531F80* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Array_140534850& tA = pPool->pElements[nIndexA];
    Array_140534850& tB = pPool->pElements[nIndexB];
    Array_140534850 tTmp(static_cast<Array_140534850&&>(tA));
    sub_00000001405340C0(&tA, &tB);
    sub_00000001405340C0(&tB, &tTmp);
}
