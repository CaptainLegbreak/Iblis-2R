// DATATBLS_LoadLowQualityItemsTxt (ItemTbls.cpp). Shape from Iblis-Codex's 1.14d body (0x00637500, credit Codex). In
// D2R the compiler fills an engine vector through a callback object (a functor whose vtable is in .rdata), the vector
// is moved into the version's data tables, and each record's name is looked up in the string table by string view.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2BinFieldStrc
{
    const char* szFieldName;                // 0x00
    int nFieldType;                         // 0x08
    int nFieldLength;                       // 0x0C
    __int64 nFieldOffset;                   // 0x10
    void* pLinkField;                       // 0x18
};

#pragma pack(push, 1)
struct D2LowQualityItemsTxt
{
    char szName[32];                        // 0x00
    uint16_t wTblId;                        // 0x20
};
#pragma pack(pop)

struct D2VectorStrc
{
    void* pData;                            // 0x00
    size_t nSize;                           // 0x08
    size_t nCapacity;                       // 0x10 (top bit: the memory is not owned)
};

struct D2TxtCallbackStrc
{
    const void* pVtbl;                      // 0x00
    D2VectorStrc* pVector;                  // 0x08
};

struct D2StringViewStrc
{
    const char* szString;                   // 0x00
    size_t nLength;                         // 0x08
};

struct D2StringTableEntryStrc
{
    char unk0x00[0x18];
    uint16_t wId;                           // 0x18
};

struct D2DataTablesStrc
{
    char unk0x00[0x16A8];
    D2VectorStrc tLowQualityItems;          // 0x16A8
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

D2AllocatorStrc* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140203F60(uint8_t nVersion, const char* szFile, const char* szName, const char* szTable, D2BinFieldStrc* pTbl, size_t nRecordSize, D2TxtCallbackStrc* pCallback);   // 0x0000000140203F60
void sub_0000000140220750(D2VectorStrc* pDest, D2VectorStrc* pSource);   // 0x0000000140220750
void sub_0000000140478500(void* pTable, D2StringTableEntryStrc** ppEntry, D2StringViewStrc* pKey);   // 0x0000000140478500
extern D2DataTablesSlotStrc g_0000000141D259C0[];   // 0x0000000141D259C0
extern const void* const g_000000014163BF10[];   // 0x000000014163BF10
extern bool g_0000000141DEBF76;   // 0x0000000141DEBF76
extern char g_000000014190A3C0[];   // 0x000000014190A3C0
extern char g_000000014190A3E0[];   // 0x000000014190A3E0
extern uint16_t g_000000014189F6E4;   // 0x000000014189F6E4

inline void VECTOR_Free(D2VectorStrc* pVector)
{
    if (!(pVector->nCapacity & 0x8000000000000000ull))
    {
        sub_0000000140B3AC60()->Free(pVector->pData);
        pVector->pData = nullptr;
    }
}

inline void VECTOR_MoveAssign(D2VectorStrc* pDest, D2VectorStrc* pSource)
{
    if (pDest != pSource)
    {
        VECTOR_Free(pDest);
        sub_0000000140220750(pDest, pSource);
    }
}

// 0x000000014021A860
void DATATBLS_LoadLowQualityItemsTxt(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_0000000141D259C0[nVersion].pDataTables;

    D2BinFieldStrc pTbl[] =
    {
        { "Name", 1, 31, 0, nullptr },
        { "end", 0, 0, 0, nullptr },
    };

    D2VectorStrc tRecords = {};
    D2TxtCallbackStrc tCallback = { g_000000014163BF10, &tRecords };
    sub_0000000140203F60(nVersion, "lowqualityitems", "lowqualityitems", "lowqualityitems", pTbl, sizeof(D2LowQualityItemsTxt), &tCallback);

    D2VectorStrc tMoved = {};
    sub_0000000140220750(&tMoved, &tRecords);
    VECTOR_Free(&tRecords);
    VECTOR_MoveAssign(&pDataTables->tLowQualityItems, &tMoved);
    VECTOR_Free(&tMoved);

    D2LowQualityItemsTxt* pRecord = (D2LowQualityItemsTxt*)pDataTables->tLowQualityItems.pData;
    D2LowQualityItemsTxt* pEnd = pRecord + pDataTables->tLowQualityItems.nSize;
    if (pRecord == pEnd)
    {
        return;
    }

    void* pStringTable = g_0000000141DEBF76 ? g_000000014190A3C0 : g_000000014190A3E0;
    const uint16_t wDefault = g_000000014189F6E4;
    for (; pRecord != pEnd; ++pRecord)
    {
        size_t nLength = 0;
        while (pRecord->szName[nLength])
        {
            ++nLength;
        }

        D2StringViewStrc tKey = { pRecord->szName, nLength };
        D2StringTableEntryStrc* pEntry;
        sub_0000000140478500(pStringTable, &pEntry, &tKey);
        pRecord->wTblId = pEntry ? pEntry->wId : wDefault;
    }
}
