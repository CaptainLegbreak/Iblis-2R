// Destructor body: destroys and frees the record vector, the three tables in reverse order, then the base part.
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
    char pad0[0x50];
    void* pData;               // +0x50
    unsigned long long nSize;
    long long nCapacity;       // negative when the buffer is borrowed
    char padEnd[0xC0 - 0x50 - 0x18];
};

void sub_00000001405B7150(Record_1405B7150* pBegin, Record_1405B7150* pEnd);   // 0x00000001405B7150
struct Object_1405A2AF0;
void sub_00000001405A2AF0(Object_1405A2AF0* self);   // 0x00000001405A2AF0

struct Element_1405A0740;
void sub_00000001404CA380(Element_1405A0740* pArray);   // 0x00000001404CA380

struct Element_1405A0740
{
    char _unk0x000[0x18];
    char tFirst[0x128];                 // 0x018
    char tSecond[0x128];                // 0x140
    char tThird[0x128];                 // 0x268
    Record_1405B7150* pRecords;         // 0x390
    unsigned long long nRecords;        // 0x398
    long long nCapacity;                // 0x3A0, negative: storage not owned
};

// 0x00000001405A2960
void sub_00000001405A2960(Element_1405A0740* pObject)
{
    sub_00000001405B7150(pObject->pRecords, pObject->pRecords + pObject->nRecords);
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pRecords;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->pRecords = nullptr;
    }
    sub_00000001405A2AF0((Object_1405A2AF0*)pObject->tThird);
    sub_00000001405A2AF0((Object_1405A2AF0*)pObject->tSecond);
    sub_00000001405A2AF0((Object_1405A2AF0*)pObject->tFirst);
    sub_00000001404CA380(pObject);
}
