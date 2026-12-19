struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Node_140C0A940;

struct Table_140C0A940
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C0A940** pBuckets;              // 0x08
};

void sub_0000000140C0A940(Table_140C0A940* pThis);   // 0x0000000140C0A940
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0

struct Array_140C06C70
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~Array_140C06C70()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_14030DBB0
{
    Array_140C06C70 tBuffer;                // 0x00
    char aUnknown18[0x18];
};

struct Array_14030DBB0
{
    Element_14030DBB0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

void sub_000000014030DBB0(Array_14030DBB0* pArray);   // 0x000000014030DBB0

struct Object_140C06C70
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x48];
    Array_140C06C70 tFirst;                 // 0x50
    char _unk0x68[0x10];
    Array_140C06C70 tSecond;                // 0x78
    char _unk0x90[0x20];
    Array_14030DBB0 tEntries;               // 0xB0
    Table_140C0A940 tTable;                 // 0xC8
    char _unk0xD8[0x18];
    Array_140C06C70 tThird;                 // 0xF0
};

// Destroys the object's members in reverse order (three owned arrays and a hash table and an entry array with their own destructors),
// then sets the base vtable.
// 0x0000000140C06C70
void sub_0000000140C06C70(Object_140C06C70* pThis)
{
    pThis->tThird.~Array_140C06C70();
    sub_0000000140C0A940(&pThis->tTable);
    sub_000000014030DBB0(&pThis->tEntries);
    pThis->tSecond.~Array_140C06C70();
    pThis->tFirst.~Array_140C06C70();
    pThis->pVtbl = g_000000014175CFD0;
}
