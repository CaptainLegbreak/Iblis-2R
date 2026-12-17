// iblis: differs D2VectorStrc scalar layout view of canonical24-byte Array argument.
// DATATBLS_LoadLowQualityItemsTxt (ItemTbls.cpp). Shape from Iblis-Codex's 1.14d body (0x00637500, credit Codex). In
// D2R the compiler fills an engine vector through a callback object (a functor whose vtable is in .rdata), the vector
// is moved into the version's data tables, and each record's name is looked up in the string table by string view.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2BinFieldStrc
{
    const char* szFieldName;                // 0x00
    unsigned long long nFieldType;          // Combined type/length view, all lengths zero here.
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
    D2VectorStrc() : pData(nullptr), nSize(0), nCapacity(0) {}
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

struct D2DataTablesStrc {char before[0x1420];void* typeLink;char gap[0x1460-0x1428];void* modLink;D2VectorStrc tLvlMaze;};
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
void sub_00000001404C4480(void* pTable, D2StringTableEntryStrc** ppEntry, D2StringViewStrc* pKey);   // 0x00000001404C4480
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40
extern const void* const g_000000014172A400[];   // 0x000000014172A400
extern bool g_0000000141EDB11E;   // 0x0000000141EDB11E
extern char g_00000001419F95B0[];   // 0x00000001419F95B0
extern char g_00000001419F95D0[];   // 0x00000001419F95D0
extern uint16_t g_000000014198E774;   // 0x000000014198E774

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

void* sub_00000001407D2ED0(); // 0x00000001407D2ED0
void sub_00000001402BCD80(D2VectorStrc*,size_t); // 0x00000001402BCD80
// Codex gameplay table schema and retail supported vector/lifecycle view.
// 0x00000001402B3DB0
void DATATBLS_LoadMonUModTxt(uint8_t nVersion) {
 D2_ASSERT(nVersion>=1&&nVersion<=3);
 auto* tables=g_0000000141E14C40[nVersion].pDataTables;
 // Non-original volatile initialization view preserves each observed scalar schema store.
 D2BinFieldStrc pTbl[16];
 volatile D2BinFieldStrc* schema=pTbl;
 schema[0].szFieldName="uniquemod"; schema[0].nFieldType=17; schema[0].nFieldOffset=0; schema[0].pLinkField=&tables->modLink;
 schema[1].szFieldName="version"; schema[1].nFieldType=3; schema[1].nFieldOffset=4; schema[1].pLinkField=nullptr;
 schema[2].szFieldName="enabled"; schema[2].nFieldType=4; schema[2].nFieldOffset=6; schema[2].pLinkField=nullptr;
 schema[3].szFieldName="xfer"; schema[3].nFieldType=4; schema[3].nFieldOffset=7; schema[3].pLinkField=nullptr;
 schema[4].szFieldName="champion"; schema[4].nFieldType=4; schema[4].nFieldOffset=8; schema[4].pLinkField=nullptr;
 schema[5].szFieldName="fpick"; schema[5].nFieldType=4; schema[5].nFieldOffset=9; schema[5].pLinkField=nullptr;
 schema[6].szFieldName="exclude1"; schema[6].nFieldType=22; schema[6].nFieldOffset=10; schema[6].pLinkField=&tables->typeLink;
 schema[7].szFieldName="exclude2"; schema[7].nFieldType=22; schema[7].nFieldOffset=12; schema[7].pLinkField=&tables->typeLink;
 schema[8].szFieldName="cpick"; schema[8].nFieldType=3; schema[8].nFieldOffset=14; schema[8].pLinkField=nullptr;
 schema[9].szFieldName="cpick (N)"; schema[9].nFieldType=3; schema[9].nFieldOffset=16; schema[9].pLinkField=nullptr;
 schema[10].szFieldName="cpick (H)"; schema[10].nFieldType=3; schema[10].nFieldOffset=18; schema[10].pLinkField=nullptr;
 schema[11].szFieldName="upick"; schema[11].nFieldType=3; schema[11].nFieldOffset=20; schema[11].pLinkField=nullptr;
 schema[12].szFieldName="upick (N)"; schema[12].nFieldType=3; schema[12].nFieldOffset=22; schema[12].pLinkField=nullptr;
 schema[13].szFieldName="upick (H)"; schema[13].nFieldType=3; schema[13].nFieldOffset=24; schema[13].pLinkField=nullptr;
 schema[14].szFieldName="constants"; schema[14].nFieldType=2; schema[14].nFieldOffset=28; schema[14].pLinkField=nullptr;
 schema[15].szFieldName="end"; schema[15].nFieldType=0; schema[15].nFieldOffset=0; schema[15].pLinkField=nullptr;

tables->modLink=sub_00000001407D2ED0();
 D2VectorStrc rows; D2TxtCallbackStrc callback={g_000000014172A400,&rows};
 sub_00000001402492B0(nVersion,"monumod","monumod","monumod",pTbl,32,&callback);
 D2VectorStrc result; sub_0000000140267810(&result,&rows);
 VECTOR_Free(&rows); VECTOR_MoveAssign(&tables->tLvlMaze,&result);
 if(!(result.nCapacity&0x8000000000000000ull))sub_0000000140BB4BD0()->Free(result.pData);
if(tables->tLvlMaze.nSize>256)sub_00000001402BCD80(&tables->tLvlMaze,256);
}
