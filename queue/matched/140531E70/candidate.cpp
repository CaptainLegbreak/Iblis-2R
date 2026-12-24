struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Record_140548680
{
    char a[0xC0];
};
void sub_0000000140548680(Record_140548680* pBegin, Record_140548680* pEnd);   // 0x0000000140548680
struct Object_1405341C0;
void sub_00000001405341C0(Object_1405341C0* self);   // 0x00000001405341C0
struct Array_14047DF50;
void sub_000000014047DF50(Array_14047DF50* pArray);   // 0x000000014047DF50
struct Object_0000000140534030;
void sub_0000000140534030(Array_14047DF50* pObject);   // 0x0000000140534030

struct Entry_140531E70
{
    void* aObject[0x24];                // 0x00, an Object_1405341C0
    bool bFlag;                         // 0x120
};

// The 0x6B0-byte element: a vector, three entries with flags, and records with inline room.
struct Array_140534850
{
    void* pFirst;                       // 0x000
    void* pLast;                        // 0x008
    void* pCapacity;                    // 0x010
    Entry_140531E70 aEntries[3];        // 0x018
    Record_140548680* pRecords;         // 0x390
    unsigned long long nRecords;        // 0x398
    long long nCapacity;                // 0x3A0, negative: storage not owned
    char aInline[0x6B0 - 0x3A8];        // 0x3A8

    // The destructor 0x140534030, inline.
    ~Array_140534850()
    {
        sub_0000000140548680(pRecords, pRecords + nRecords);
        if (nCapacity >= 0)
        {
            void* pMemory = pRecords;
            sub_0000000140B3AC60()->Free(pMemory);
            pRecords = nullptr;
        }
        sub_00000001405341C0((Object_1405341C0*)aEntries[2].aObject);
        sub_00000001405341C0((Object_1405341C0*)aEntries[1].aObject);
        sub_00000001405341C0((Object_1405341C0*)aEntries[0].aObject);
        sub_000000014047DF50((Array_14047DF50*)this);
    }
};
Array_140534850* sub_0000000140533F00(Array_140534850* pThis, Array_140534850* pOther);   // 0x0000000140533F00
Array_140534850* sub_00000001405340C0(Array_140534850* pThis, Array_140534850* pOther);   // 0x00000001405340C0
// iblis: differs the move assignment returns this (its body ends with mov rax, rdi); the other unit's caller ignores the result and names the type Item_140531F80

struct Owner_140531E70
{
    char pad00[0x38];
    Array_140534850* pBegin;            // 0x38
    Array_140534850* pEnd;              // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes element nIndex by moving the last element into its place and dropping the last one.
// 0x0000000140531E70
void Owner_140531E70::RemoveAt(unsigned long long nIndex)
{
    alignas(8) char aStorage[sizeof(Array_140534850)];
    Array_140534850* pLast = (Array_140534850*)aStorage;
    sub_0000000140533F00(pLast, pEnd - 1);
    sub_00000001405340C0(&pBegin[nIndex], pLast);
    sub_0000000140534030((Array_14047DF50*)((Object_0000000140534030*)(pEnd - 1)));
    --pEnd;
    pLast->~Array_140534850();
}
