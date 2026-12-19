// Non-original selected-qualified link initialization; actual same32B members/writes.
// iblis: differs D2VectorStrc scalar layout view of canonical24-byte Array argument.
// sub_00000001402B9D70 (MonsterTbls.cpp). Shape from Iblis-Codex's 1.14d body (0x00637500, credit Codex). In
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
    void* volatile pLinkField;                       // 0x18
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

struct D2DataTablesStrc {char before[0x1178];D2VectorStrc monLevels;};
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
void sub_00000001402BDC80(D2VectorStrc* pDest, D2VectorStrc* pSource);   // 0x00000001402BDC80
void sub_00000001404C4480(void* pTable, D2StringTableEntryStrc** ppEntry, D2StringViewStrc* pKey);   // 0x00000001404C4480
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40
extern const void* const g_000000014172A490[];   // 0x000000014172A490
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
        sub_00000001402BDC80(pDest, pSource);
    }
}

void* sub_00000001407D2ED0(); // 0x00000001407D2ED0

// Actual complete Codex MonsterTbls3010 LoadMonLvlTxt, master3A11C0 maps old398FE0.
// All31schema names/offsets,120B record and vector1178 independently corroborate current fullflow.
// 0x00000001402B9D70
void sub_00000001402B9D70(uint8_t nVersion) {
 D2_ASSERT(nVersion>=1&&nVersion<=3);
 auto* tables=g_0000000141E14C40[nVersion].pDataTables;
    D2BinFieldStrc pTbl[] =
    {
        { "AC", 2, 0, 0, 0 },
        { "AC(N)", 2, 0, 4, 0 },
        { "AC(H)", 2, 0, 8, 0 },
        { "TH", 2, 0, 24, 0 },
        { "TH(N)", 2, 0, 28, 0 },
        { "TH(H)", 2, 0, 32, 0 },
        { "HP", 2, 0, 48, 0 },
        { "HP(N)", 2, 0, 52, 0 },
        { "HP(H)", 2, 0, 56, 0 },
        { "DM", 2, 0, 72, 0 },
        { "DM(N)", 2, 0, 76, 0 },
        { "DM(H)", 2, 0, 80, 0 },
        { "XP", 2, 0, 96, 0 },
        { "XP(N)", 2, 0, 100, 0 },
        { "XP(H)", 2, 0, 104, 0 },
        { "L-AC", 2, 0, 12, 0 },
        { "L-AC(N)", 2, 0, 16, 0 },
        { "L-AC(H)", 2, 0, 20, 0 },
        { "L-TH", 2, 0, 36, 0 },
        { "L-TH(N)", 2, 0, 40, 0 },
        { "L-TH(H)", 2, 0, 44, 0 },
        { "L-HP", 2, 0, 60, 0 },
        { "L-HP(N)", 2, 0, 64, 0 },
        { "L-HP(H)", 2, 0, 68, 0 },
        { "L-DM", 2, 0, 84, 0 },
        { "L-DM(N)", 2, 0, 88, 0 },
        { "L-DM(H)", 2, 0, 92, 0 },
        { "L-XP", 2, 0, 108, 0 },
        { "L-XP(N)", 2, 0, 112, 0 },
        { "L-XP(H)", 2, 0, 116, 0 },
        { "end", 0, 0, 0, 0 },
    };

 D2VectorStrc rows; D2TxtCallbackStrc callback={g_000000014172A490,&rows};
 sub_00000001402492B0(nVersion,"MonLvl","MonLvl","MonLvl",pTbl,120,&callback);
 D2VectorStrc result; sub_00000001402BDC80(&result,&rows);
 VECTOR_Free(&rows); VECTOR_MoveAssign(&tables->monLevels,&result);
 if(!(result.nCapacity&0x8000000000000000ull))sub_0000000140BB4BD0()->Free(result.pData);

}

