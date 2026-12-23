struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_1405B7150
{
    char a[0xC0];
};
void sub_00000001405B7150(Record_1405B7150* pBegin, Record_1405B7150* pEnd);   // 0x00000001405B7150
struct Object_1405A2AF0;
void sub_00000001405A2AF0(Object_1405A2AF0* self);   // 0x00000001405A2AF0
struct Array_1404CA380;
void sub_00000001404CA380(Array_1404CA380* pArray);   // 0x00000001404CA380
struct Object_00000001405A2960;
void sub_00000001405A2960(Array_1404CA380* pObject);   // 0x00000001405A2960

struct Entry_1405A07A0
{
    void* aObject[0x24];                // 0x00, an Object_1405A2AF0
    bool bFlag;                         // 0x120
};

// The 0x6B0-byte element: a vector, three entries with flags, and records with inline room.
struct Array_1405A3180
{
    void* pFirst;                       // 0x000
    void* pLast;                        // 0x008
    void* pCapacity;                    // 0x010
    Entry_1405A07A0 aEntries[3];        // 0x018
    Record_1405B7150* pRecords;         // 0x390
    unsigned long long nRecords;        // 0x398
    long long nCapacity;                // 0x3A0, negative: storage not owned
    char aInline[0x6B0 - 0x3A8];        // 0x3A8

    // The destructor 0x1405A2960, inline.
    ~Array_1405A3180()
    {
        sub_00000001405B7150(pRecords, pRecords + nRecords);
        if (nCapacity >= 0)
        {
            void* pMemory = pRecords;
            sub_0000000140BB4BD0()->Free(pMemory);
            pRecords = nullptr;
        }
        sub_00000001405A2AF0((Object_1405A2AF0*)aEntries[2].aObject);
        sub_00000001405A2AF0((Object_1405A2AF0*)aEntries[1].aObject);
        sub_00000001405A2AF0((Object_1405A2AF0*)aEntries[0].aObject);
        sub_00000001404CA380((Array_1404CA380*)this);
    }
};
Array_1405A3180* sub_00000001405A2830(Array_1405A3180* pThis, Array_1405A3180* pOther);   // 0x00000001405A2830
Array_1405A3180* sub_00000001405A29F0(Array_1405A3180* pThis, Array_1405A3180* pOther);   // 0x00000001405A29F0
// iblis: differs the move assignment returns this (its body ends with mov rax, rdi); the other unit's caller ignores the result and names the type Item_1405A08B0

struct Owner_1405A07A0
{
    char pad00[0x38];
    Array_1405A3180* pBegin;            // 0x38
    Array_1405A3180* pEnd;              // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes element nIndex by moving the last element into its place and dropping the last one.
// 0x00000001405A07A0
void Owner_1405A07A0::RemoveAt(unsigned long long nIndex)
{
    alignas(8) char aStorage[sizeof(Array_1405A3180)];
    Array_1405A3180* pLast = (Array_1405A3180*)aStorage;
    sub_00000001405A2830(pLast, pEnd - 1);
    sub_00000001405A29F0(&pBegin[nIndex], pLast);
    sub_00000001405A2960((Array_1404CA380*)((Object_00000001405A2960*)(pEnd - 1)));
    --pEnd;
    pLast->~Array_1405A3180();
}
