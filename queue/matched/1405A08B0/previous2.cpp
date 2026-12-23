// Swaps two components of an EnTT storage: a head, three members and a small vector of records.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_1405B7150
{
    char aData[0xC0];
};
void sub_00000001405B7150(Record_1405B7150* pFirst, Record_1405B7150* pLast);   // 0x00000001405B7150
struct Object_1405A2AF0;
void sub_00000001405A2AF0(Object_1405A2AF0* pObject);   // 0x00000001405A2AF0
struct Array_1404CA380;
void sub_00000001404CA380(Array_1404CA380* pThis);   // 0x00000001404CA380

struct Outer_1405A2830
{
    char tHead[0x18];               // 0x000
    char tFirst[0x128];             // 0x018
    char tSecond[0x128];            // 0x140
    char tThird[0x128];             // 0x268
    Record_1405B7150* pRecords;     // 0x390
    unsigned long long nRecords;    // 0x398
    long long nCapacity;            // 0x3A0, negative when the storage is not owned
    char aInline[0x6B0 - 0x3A8];    // 0x3A8

    Outer_1405A2830(Outer_1405A2830&& other) noexcept;   // 0x00000001405A2830
    __forceinline ~Outer_1405A2830()
    {
        sub_00000001405B7150(pRecords, pRecords + nRecords);
        if (nCapacity >= 0)
        {
            void* p = pRecords;
            sub_0000000140BB4BD0()->Free(p);
            pRecords = 0;
        }
        sub_00000001405A2AF0(reinterpret_cast<Object_1405A2AF0*>(tThird));
        sub_00000001405A2AF0(reinterpret_cast<Object_1405A2AF0*>(tSecond));
        sub_00000001405A2AF0(reinterpret_cast<Object_1405A2AF0*>(tFirst));
        sub_00000001404CA380(reinterpret_cast<Array_1404CA380*>(tHead));
    }
};

Outer_1405A2830* sub_00000001405A29F0(Outer_1405A2830* pThis, Outer_1405A2830* pOther);   // 0x00000001405A29F0

struct Pool_1405A08B0
{
    char unk0x00[0x38];
    Outer_1405A2830* pElements;                // 0x38
};

// 0x00000001405A08B0
void sub_00000001405A08B0(Pool_1405A08B0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Outer_1405A2830& tA = pPool->pElements[nIndexA];
    Outer_1405A2830& tB = pPool->pElements[nIndexB];
    Outer_1405A2830 tTmp(static_cast<Outer_1405A2830&&>(tA));
    sub_00000001405A29F0(&tA, &tB);
    sub_00000001405A29F0(&tB, &tTmp);
}
