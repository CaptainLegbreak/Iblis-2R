// iblis: differs D2VectorStrc scalar layout view of canonical24-byte Array argument.
// DATATBLS_LoadMonUModTxt (MonsterTbls.cpp). Shape from Iblis-Codex's 1.14d body (0x00637500, credit Codex). In
// D2R the compiler fills an engine vector through a callback object (a functor whose vtable is in .rdata), the vector
// is moved into the version's data tables, and each record's name is looked up in the string table by string view.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2BinFieldStrc
{
    const char* szFieldName;                // 0x00
    int nFieldType; int nFieldLength; // Actual supported32B schema.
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

// Actual40B inline capacity/16B active functor, supported paired93847 and loader templates.
struct D2TxtCallbackStrc {
 struct Functor {const void* pVtbl;D2VectorStrc*pVector;Functor(){}};
 union {Functor object;void* aInlineData[5];};
 D2TxtCallbackStrc(const void*v,D2VectorStrc*r):object(){object.pVector=r;object.pVtbl=v;}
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
        void* const allocation=pVector->pData;
        auto* allocator=sub_0000000140BB4BD0();
        allocator->Free(allocation);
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
    D2BinFieldStrc pTbl[] =
    {
        { "uniquemod", 17, 0, 0x00, &tables->modLink },
        { "version", 3, 0, 0x04, nullptr },
        { "enabled", 4, 0, 0x06, nullptr },
        { "xfer", 4, 0, 0x07, nullptr },
        { "champion", 4, 0, 0x08, nullptr },
        { "fpick", 4, 0, 0x09, nullptr },
        { "exclude1", 22, 0, 0x0A, &tables->typeLink },
        { "exclude2", 22, 0, 0x0C, &tables->typeLink },
        { "cpick", 3, 0, 0x0E, nullptr },
        { "cpick (N)", 3, 0, 0x10, nullptr },
        { "cpick (H)", 3, 0, 0x12, nullptr },
        { "upick", 3, 0, 0x14, nullptr },
        { "upick (N)", 3, 0, 0x16, nullptr },
        { "upick (H)", 3, 0, 0x18, nullptr },
        { "constants", 2, 0, 0x1C, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

tables->modLink=sub_00000001407D2ED0();
 D2VectorStrc rows; D2TxtCallbackStrc callback={g_000000014172A400,&rows};
 sub_00000001402492B0(nVersion,"monumod","monumod","monumod",pTbl,32,&callback);
 D2VectorStrc result; sub_0000000140267810(&result,&rows);
 VECTOR_Free(&rows); VECTOR_MoveAssign(&tables->tLvlMaze,&result);
 if(!(result.nCapacity&0x8000000000000000ull))sub_0000000140BB4BD0()->Free(result.pData);
if(tables->tLvlMaze.nSize>256)sub_00000001402BCD80(&tables->tLvlMaze,256);
}
