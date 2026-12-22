// iblis: std:c++17
#include "D2Assert.h"

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slot0;
    void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140069240{unsigned long long nBuckets;void*ppBuckets;};
void sub_0000000140069240(Map_140069240*); // 0x0000000140069240
struct Header{void*data;unsigned long long count;long long capacity;Map_140069240 map;};

// A blz vector whose capacity's top bit says the storage is not owned.
struct Array_1402BAB40
{
    void* pData;
    long long nSize;
    union
    {
        long long nCapacity;
        struct
        {
            unsigned long long capacity : 63;
            unsigned long long notOwned : 1;
        };
    };
};

__forceinline void ClearAndShrink_1402BAB40(Array_1402BAB40* pArray)
{
    pArray->nSize = 0;
    unsigned long long nCap = static_cast<unsigned long long>(pArray->nCapacity) & 0x7fffffffffffffffull;
    if (static_cast<unsigned long long>(pArray->nSize) < nCap && pArray->nCapacity >= 0)
    {
        auto data = pArray->pData;
        auto alloc = sub_0000000140BB4BD0();
        alloc->pVtbl->Free(alloc, data);
        pArray->capacity = 0;
        pArray->pData = nullptr;
    }
}

struct D2DataTablesStrc
{
    char pad0000[0x1190];
    Array_1402BAB40 tFirst;                 // 0x1190
    Header* pHeader;                        // 0x11A8
    Array_1402BAB40 tSecond;                // 0x11B0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40

// Empties and frees the version's two arrays and its header (map, storage, then the header itself).
// 0x00000001402BAB40
void sub_00000001402BAB40(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    ClearAndShrink_1402BAB40(&pTables->tFirst);
    Header* header = pTables->pHeader;
    if (header)
    {
        sub_00000001407D0100();
        sub_0000000140069240(&header->map);
        if (header->capacity >= 0)
        {
            auto data = header->data;
            auto alloc = sub_0000000140BB4BD0();
            alloc->pVtbl->Free(alloc, data);
            header->data = nullptr;
        }
        g_0000000141D0B100.pVtbl->Free(&g_0000000141D0B100, header);
    }
    ClearAndShrink_1402BAB40(&pTables->tSecond);
}
