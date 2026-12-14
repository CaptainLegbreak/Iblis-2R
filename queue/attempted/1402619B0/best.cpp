// DATATBLS_LoadItemRatioTxt (ItemTbls.cpp). Fields from D2MOO's D2ItemRatioTxt. In D2R the table is read into an
// engine vector through a callback object, then moved into the version's data tables.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

// The original stores every offset and link of the field table separately; volatile keeps them from merging.
struct D2BinFieldStrc
{
    const char* szFieldName;                // 0x00
    int nFieldType;                         // 0x08
    int nFieldLength;                       // 0x0C
    volatile __int64 nFieldOffset;          // 0x10
    void* volatile pLinkField;              // 0x18
};

struct D2ItemRatioTxt
{
    int dwUnique;                           // 0x00
    int dwUniqueDivisor;                    // 0x04
    int dwUniqueMin;                        // 0x08
    int dwRare;                             // 0x0C
    int dwRareDivisor;                      // 0x10
    int dwRareMin;                          // 0x14
    int dwSet;                              // 0x18
    int dwSetDivisor;                       // 0x1C
    int dwSetMin;                           // 0x20
    int dwMagic;                            // 0x24
    int dwMagicDivisor;                     // 0x28
    int dwMagicMin;                         // 0x2C
    int dwHiQuality;                        // 0x30
    int dwHiQualityDivisor;                 // 0x34
    int dwNormal;                           // 0x38
    int dwNormalDivisor;                    // 0x3C
    uint16_t wVersion;                      // 0x40
    uint8_t nUber;                          // 0x42
    uint8_t nClassSpecific;                 // 0x43
};

struct D2VectorStrc
{
    void* pData;                            // 0x00
    size_t nSize;                           // 0x08
    size_t nCapacity;                       // 0x10 (top bit: the memory is not owned)

    D2VectorStrc() : pData(nullptr), nSize(0), nCapacity(0) {}
};

struct D2TxtCallbackStrc
{
    const void* pVtbl;                      // 0x00
    D2VectorStrc* pVector;                  // 0x08
    void* pUnused0x10;                      // 0x10
    void* pUnused0x18;                      // 0x18
};

struct D2DataTablesStrc
{
    char unk0x00[0x16C0];
    D2VectorStrc tItemRatio;                // 0x16C0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(size_t nSize, size_t nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

D2AllocatorStrc* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_00000001402492B0(uint8_t nVersion, const char* szFile, const char* szName, const char* szTable, D2BinFieldStrc* pTbl, size_t nRecordSize, D2TxtCallbackStrc* pCallback);   // 0x00000001402492B0
void sub_000000014024D1A0(D2VectorStrc* pDest, D2VectorStrc* pSource);   // 0x000000014024D1A0
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40
extern const void* const g_0000000141725F70[];   // 0x0000000141725F70

inline void VECTOR_Free(D2VectorStrc* pVector)
{
    if (!(pVector->nCapacity & 0x8000000000000000ull))
    {
        sub_0000000140BB4BD0()->Free(pVector->pData);
        pVector->pData = nullptr;
    }
}

// 0x00000001402619B0
void DATATBLS_LoadItemRatioTxt(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;

    D2BinFieldStrc pTbl[] =
    {
        { "Version", 3, 0, 0x40, nullptr },
        { "Uber", 4, 0, 0x42, nullptr },
        { "Class Specific", 4, 0, 0x43, nullptr },
        { "Unique", 2, 0, 0x00, nullptr },
        { "UniqueDivisor", 2, 0, 0x04, nullptr },
        { "UniqueMin", 2, 0, 0x08, nullptr },
        { "Rare", 2, 0, 0x0C, nullptr },
        { "RareDivisor", 2, 0, 0x10, nullptr },
        { "RareMin", 2, 0, 0x14, nullptr },
        { "Set", 2, 0, 0x18, nullptr },
        { "SetDivisor", 2, 0, 0x1C, nullptr },
        { "SetMin", 2, 0, 0x20, nullptr },
        { "Magic", 2, 0, 0x24, nullptr },
        { "MagicDivisor", 2, 0, 0x28, nullptr },
        { "MagicMin", 2, 0, 0x2C, nullptr },
        { "HiQuality", 2, 0, 0x30, nullptr },
        { "HiQualityDivisor", 2, 0, 0x34, nullptr },
        { "Normal", 2, 0, 0x38, nullptr },
        { "NormalDivisor", 2, 0, 0x3C, nullptr },
        { "end", 0, 0, 0, nullptr },
    };

    D2VectorStrc tRecords;
    D2TxtCallbackStrc tCallback;
    tCallback.pVtbl = g_0000000141725F70;
    tCallback.pVector = &tRecords;
    sub_00000001402492B0(nVersion, "itemratio", "itemratio", "itemratio", pTbl, sizeof(D2ItemRatioTxt), &tCallback);

    D2VectorStrc tMoved;
    sub_000000014024D1A0(&tMoved, &tRecords);
    VECTOR_Free(&tRecords);
    if (&pDataTables->tItemRatio != &tMoved)
    {
        VECTOR_Free(&pDataTables->tItemRatio);
        sub_000000014024D1A0(&pDataTables->tItemRatio, &tMoved);
    }
    VECTOR_Free(&tMoved);
}
