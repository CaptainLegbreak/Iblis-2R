// Destructor body: destroys and frees the record vector, the three tables in reverse order, then the base part.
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
    char pad0[0x50];
    void* pData;               // +0x50
    unsigned long long nSize;
    long long nCapacity;       // negative when the buffer is borrowed
    char padEnd[0xC0 - 0x50 - 0x18];
};

void sub_0000000140548680(Record_140548680* pBegin, Record_140548680* pEnd);   // 0x0000000140548680
struct Object_1405341C0;
void sub_00000001405341C0(Object_1405341C0* self);   // 0x00000001405341C0

struct Array_14047DF50;
void sub_000000014047DF50(Array_14047DF50* pArray);   // 0x000000014047DF50

struct Array_14047DF50
{
    char _unk0x000[0x18];
    char tFirst[0x128];                 // 0x018
    char tSecond[0x128];                // 0x140
    char tThird[0x128];                 // 0x268
    Record_140548680* pRecords;         // 0x390
    unsigned long long nRecords;        // 0x398
    long long nCapacity;                // 0x3A0, negative: storage not owned
};

// 0x0000000140534030
void sub_0000000140534030(Array_14047DF50* pObject)
{
    sub_0000000140548680(pObject->pRecords, pObject->pRecords + pObject->nRecords);
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pRecords;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->pRecords = nullptr;
    }
    sub_00000001405341C0((Object_1405341C0*)pObject->tThird);
    sub_00000001405341C0((Object_1405341C0*)pObject->tSecond);
    sub_00000001405341C0((Object_1405341C0*)pObject->tFirst);
    sub_000000014047DF50(pObject);
}
