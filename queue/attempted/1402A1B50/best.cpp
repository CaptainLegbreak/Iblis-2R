// iblis: std:c++17
// DATATBLS_LoadLowQualityItemsTxt (ItemTbls.cpp). Shape from Iblis-Codex's 1.14d body (0x00637500, credit Codex). In
// D2R the compiler fills an engine vector through a callback object (a functor whose vtable is in .rdata), the vector
// is moved into the version's data tables, and each record's name is looked up in the string table by string view.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2BinFieldStrc
{
    D2BinFieldStrc(const char* name,int type,int length,__int64 offset,void* link) : szFieldName(name), nFieldType(type), nFieldLength(length), nFieldOffset(offset), pLinkField(link) {}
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

struct D2DataTablesStrc
{
    char unk0x00[0x18F8];
    D2VectorStrc tLvlMaze;          // 0x18F8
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
void sub_000000014029C950(D2VectorStrc* pDest, D2VectorStrc* pSource);   // 0x000000014029C950
void sub_00000001404C4480(void* pTable, D2StringTableEntryStrc** ppEntry, D2StringViewStrc* pKey);   // 0x00000001404C4480
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40
extern const void* const g_0000000141729590[];   // 0x0000000141729590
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
        sub_000000014029C950(pDest, pSource);
    }
}

// Codex 0061F380 LvlTbls.cpp, adapted with existing verified 93847 reference and retail observed vector flow.
// 0x00000001402A1B50
void DATATBLS_LoadLvlMazeTxt(uint8_t nVersion)
{
    D2BinFieldStrc pTbl[] = {
        {"Level",2,0,0,nullptr},{"Rooms",2,0,4,nullptr},{"Rooms(N)",2,0,8,nullptr},
        {"Rooms(H)",2,0,12,nullptr},{"SizeX",2,0,16,nullptr},{"SizeY",2,0,20,nullptr},
        {"Merge",2,0,24,nullptr},{"end",0,0,0,nullptr}};
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* tables=g_0000000141E14C40[nVersion].pDataTables;
    D2VectorStrc rows;
    D2TxtCallbackStrc callback={g_0000000141729590,&rows};
    sub_00000001402492B0(nVersion,"LvlMaze","LvlMaze","LvlMaze",pTbl,28,&callback);
    D2VectorStrc result;
    sub_000000014029C950(&result,&rows);
    VECTOR_Free(&rows);
    VECTOR_MoveAssign(&tables->tLvlMaze,&result);
    if (!(result.nCapacity & 0x8000000000000000ull)) sub_0000000140BB4BD0()->Free(result.pData);
}
