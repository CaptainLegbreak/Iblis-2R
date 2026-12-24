struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Node_140B8FC70;

struct Table_140B8FC70
{
    unsigned long long nBucketCount;        // 0x00
    Node_140B8FC70** pBuckets;              // 0x08
};

void sub_0000000140B8FC70(Table_140B8FC70* pThis);   // 0x0000000140B8FC70
extern const char g_0000000141670118[];   // 0x0000000141670118

struct Array_140B8C150
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~Array_140B8C150()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_1402C4B40
{
    Array_140B8C150 tBuffer;                // 0x00
    char aUnknown18[0x18];
};

struct Array_1402C4B40
{
    Element_1402C4B40* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

void sub_00000001402C4B40(Array_1402C4B40* pArray);   // 0x00000001402C4B40

struct Object_140B8C150
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x48];
    Array_140B8C150 tFirst;                 // 0x50
    char _unk0x68[0x10];
    Array_140B8C150 tSecond;                // 0x78
    char _unk0x90[0x20];
    Array_1402C4B40 tEntries;               // 0xB0
    Table_140B8FC70 tTable;                 // 0xC8
    char _unk0xD8[0x18];
    Array_140B8C150 tThird;                 // 0xF0
};

// Destroys the object's members in reverse order (three owned arrays and a hash table and an entry array with their own destructors),
// then sets the base vtable.
// 0x0000000140B8C150
void sub_0000000140B8C150(Object_140B8C150* pThis)
{
    pThis->tThird.~Array_140B8C150();
    sub_0000000140B8FC70(&pThis->tTable);
    sub_00000001402C4B40(&pThis->tEntries);
    pThis->tSecond.~Array_140B8C150();
    pThis->tFirst.~Array_140B8C150();
    pThis->pVtbl = g_0000000141670118;
}
