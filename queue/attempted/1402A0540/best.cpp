#include "D2Assert.h"
// iblis: std:c++17

typedef unsigned char uint8_t;
typedef unsigned long long U64;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
typedef void* (*AllocFn_00000001402A5140)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_00000001402A5140 { void* pSlot0; AllocFn_00000001402A5140 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1402A4920;
struct Element_1402A4920;
void sub_00000001402A4920(Array_1402A4920* pThis, Element_1402A4920* pDest);   // 0x00000001402A4920

struct Grow_00000001402A5140
{
    Element_1402A4920* pData;
    unsigned long long nSize;
    union
    {
        unsigned long long nRaw;
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bExternal : 1;
        };
    };
};

struct Other_1402A0540;
struct OtherArray_1402A0540
{
    Other_1402A0540* pData;
    unsigned long long nSize;
    union
    {
        unsigned long long nRaw;
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bExternal : 1;
        };
    };
};

struct D2DataTablesStrc
{
    char unk0x00[0x14C0];
    Grow_00000001402A5140 tRecords;             // 0x14C0
    char unk0x14D8[0x18E0 - 0x14D8];
    OtherArray_1402A0540 tOthers;               // 0x18E0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// Gives back the storage the array no longer needs: moves the elements into a block of exactly their size, or frees the block when it is empty.
inline void ShrinkToFit_1402A0540(Grow_00000001402A5140* pArray)
{
    const U64 nSize = pArray->nSize;
    if (nSize < pArray->nCapacity && !pArray->bExternal)
    {
        if (nSize)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            AllocFn_00000001402A5140 pfnAlloc = (*(AllocatorVtbl_00000001402A5140**)pAllocator)->pfnAlloc;
            Element_1402A4920* pData = (Element_1402A4920*)pfnAlloc(pAllocator, nSize * 0x9c, 0x10);
            sub_00000001402A4920((Array_1402A4920*)pArray, pData);
            pArray->pData = pData;
            pArray->nRaw = pArray->nSize & 0x7FFFFFFFFFFFFFFF;
        }
        else
        {
            sub_0000000140BB4BD0()->Free(pArray->pData);
            pArray->nCapacity = 0;
            pArray->pData = nullptr;
        }
    }
}

inline void FreeIfEmpty_1402A0540(OtherArray_1402A0540* pArray)
{
    if (pArray->nSize < pArray->nCapacity && !pArray->bExternal)
    {
        sub_0000000140BB4BD0()->Free(pArray->pData);
        pArray->nCapacity = 0;
        pArray->pData = nullptr;
    }
}

// Empties the version's record and other arrays and gives their storage back.
// 0x00000001402A0540
void sub_00000001402A0540(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    Grow_00000001402A5140* pRecords = &pDataTables->tRecords;
    pDataTables->tRecords.nSize = 0;
    ShrinkToFit_1402A0540(pRecords);
    pDataTables->tOthers.nSize = 0;
    FreeIfEmpty_1402A0540(&pDataTables->tOthers);
}
