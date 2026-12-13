// DATATBLS_LoadBooksTxt: same D2R loader frame as DATATBLS_LoadLowQualityItemsTxt (0x140261760). The bin-field
// table is filled, the records are read into an engine vector through a callable (vtable in .rdata), and the vector
// is moved into the version's data tables.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2BinFieldStrc
{
    const char* szFieldName;                // 0x00
    int nFieldType;                         // 0x08
    int nFieldLength;                       // 0x0C
    __int64 nFieldOffset;                   // 0x10
    void* pLinkField;                       // 0x18
};

struct D2VectorStrc
{
    void* pData;                            // 0x00
    size_t nSize;                           // 0x08
    size_t nCapacity;                       // 0x10 (top bit: the memory is not owned)
};

struct D2TxtCallbackStrc
{
    void** pVtbl;                           // 0x00
    D2VectorStrc* pVector;                  // 0x08
    void* pUnused[2];                       // 0x10
};

struct D2DataTablesStrc
{
    char unk0x00[0x1200];
    char pSkillLinker[0x490];               // 0x1200
    D2VectorStrc tBooks;                    // 0x1690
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
void sub_0000000140267810(D2VectorStrc* pDest, D2VectorStrc* pSource);   // 0x0000000140267810
void sub_000000014023D9F0();   // 0x000000014023D9F0
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40
extern void* g_00000001417281A8[];   // 0x00000001417281A8

inline void VECTOR_Free(D2VectorStrc* pVector)
{
    if (!(pVector->nCapacity & 0x8000000000000000ull))
    {
        sub_0000000140BB4BD0()->Free(pVector->pData);
        pVector->pData = nullptr;
    }
}

inline void VECTOR_MoveAssign(D2VectorStrc* pDest, D2VectorStrc* pSource)
{
    if (pDest != pSource)
    {
        VECTOR_Free(pDest);
        sub_0000000140267810(pDest, pSource);
    }
}

// 0x0000000140261450
void DATATBLS_LoadBooksTxt(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;

    D2BinFieldStrc pTbl[10];
    pTbl[0].szFieldName = "name";
    pTbl[0].nFieldType = 24;
    pTbl[0].nFieldLength = 0;
    pTbl[0].nFieldOffset = 0;
    pTbl[0].pLinkField = (void*)sub_000000014023D9F0;
    pTbl[1].szFieldName = "scrollspellcode";
    pTbl[1].nFieldType = 9;
    pTbl[1].nFieldLength = 0;
    pTbl[1].nFieldOffset = 0x18;
    pTbl[1].pLinkField = nullptr;
    pTbl[2].szFieldName = "bookspellcode";
    pTbl[2].nFieldType = 9;
    pTbl[2].nFieldLength = 0;
    pTbl[2].nFieldOffset = 0x1C;
    pTbl[2].pLinkField = nullptr;
    pTbl[3].szFieldName = "pSpell";
    pTbl[3].nFieldType = 2;
    pTbl[3].nFieldLength = 0;
    pTbl[3].nFieldOffset = 4;
    pTbl[3].pLinkField = nullptr;
    pTbl[4].szFieldName = "scrollskill";
    pTbl[4].nFieldType = 21;
    pTbl[4].nFieldLength = 0;
    pTbl[4].nFieldOffset = 8;
    pTbl[4].pLinkField = pDataTables->pSkillLinker;
    pTbl[5].szFieldName = "bookskill";
    pTbl[5].nFieldType = 21;
    pTbl[5].nFieldLength = 0;
    pTbl[5].nFieldOffset = 0x0C;
    pTbl[5].pLinkField = pDataTables->pSkillLinker;
    pTbl[6].szFieldName = "spellicon";
    pTbl[6].nFieldType = 4;
    pTbl[6].nFieldLength = 0;
    pTbl[6].nFieldOffset = 2;
    pTbl[6].pLinkField = nullptr;
    pTbl[7].szFieldName = "basecost";
    pTbl[7].nFieldType = 2;
    pTbl[7].nFieldLength = 0;
    pTbl[7].nFieldOffset = 0x10;
    pTbl[7].pLinkField = nullptr;
    pTbl[8].szFieldName = "costpercharge";
    pTbl[8].nFieldType = 2;
    pTbl[8].nFieldLength = 0;
    pTbl[8].nFieldOffset = 0x14;
    pTbl[8].pLinkField = nullptr;
    pTbl[9].szFieldName = "end";
    pTbl[9].nFieldType = 0;
    pTbl[9].nFieldLength = 0;
    pTbl[9].nFieldOffset = 0;
    pTbl[9].pLinkField = nullptr;

    D2VectorStrc tRecords = {};
    D2TxtCallbackStrc tCallback;
    tCallback.pVtbl = g_00000001417281A8;
    tCallback.pVector = &tRecords;
    sub_00000001402492B0(nVersion, "books", "books", "books", pTbl, 0x20, &tCallback);

    D2VectorStrc tMoved = {};
    sub_0000000140267810(&tMoved, &tRecords);
    VECTOR_Free(&tRecords);
    VECTOR_MoveAssign(&pDataTables->tBooks, &tMoved);
    VECTOR_Free(&tMoved);
}
