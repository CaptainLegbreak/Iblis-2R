struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Table_0000000140761F90
{
    void* pFirst;                   // 0x00
    void* pLast;                    // 0x08
    void* pEnd;                     // 0x10
    unsigned long long nBuckets;    // 0x18
    void* pBuckets;                 // 0x20
    unsigned long long nCount;      // 0x28
    union
    {
        struct
        {
            float fMaxLoad;         // 0x30
            int nUnknown34;         // 0x34
        };
        unsigned long long qwLoad;  // 0x30
    };
    int nUnknown38;                 // 0x38
    int nIndex;                     // 0x3C
};

// 0x0000000140761F90
Table_0000000140761F90* sub_0000000140761F90()
{
    sub_000000014075F1C0();
    Table_0000000140761F90* pTableLocal = (Table_0000000140761F90*)((D2AllocatorStrc*)((char*)&allocator))->Alloc(sizeof(Table_0000000140761F90), 16);
    Table_0000000140761F90*& pTable = pTableLocal;
    pTable->pEnd = nullptr;
    pTable->qwLoad = 0;
    pTable->nUnknown38 = 0;
    pTable->pFirst = nullptr;
    pTable->pLast = nullptr;
    pTable->nBuckets = 8;
    pTable->nCount = 0;
    pTable->pBuckets = nullptr;
    pTable->fMaxLoad = 1.0f;
    pTable->nIndex = -1;
    return pTable;
}
