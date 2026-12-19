// DATATBLS_LoadMonSeqTxt (MonsterTbls.cpp). Shape from Iblis-Codex's 1.14d body (0x00637500, credit Codex). In
// D2R the compiler fills an engine vector through a callback object (a functor whose vtable is in .rdata), the vector
// is moved into the version's data tables, and each record's name is looked up in the string table by string view.
#include "D2Assert.h"


typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

// Non-original qualified schema initialization view; same32B fields, actual one write per offset/link.
struct D2BinFieldStrc
{

    const char* szFieldName;                // 0x00
    int nFieldType;                         // 0x08
    int nFieldLength;                       // 0x0C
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

// Actual40B inline storage,16B active functor from supported2FB1D0/2FB2D0 loader templates.
struct D2TxtCallbackStrc {
 struct Functor { const void* pVtbl; D2VectorStrc* pVector; Functor(){} };
 union { Functor object; void* aInlineData[5]; };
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

#pragma pack(push,1)
struct SeqRow { short sequence; unsigned char mode,frame,dir,event; };
#pragma pack(pop)
struct SeqInfo { SeqRow* first; int seqFrames,frames,rate; int tail; };
struct D2DataTablesStrc {
 char beforeMode[0xB8]; void* modeLink;
 char beforeRows[0x1190-0xC0]; D2VectorStrc tLvlMaze;
 void* seqLink;
 SeqInfo* info;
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
void sub_00000001402BDDE0(D2VectorStrc* pDest, D2VectorStrc* pSource);   // 0x00000001402BDDE0
void sub_00000001404C4480(void* pTable, D2StringTableEntryStrc** ppEntry, D2StringViewStrc* pKey);   // 0x00000001404C4480
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40
extern const void* const g_000000014172A430[];   // 0x000000014172A430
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
        sub_00000001402BDDE0(pDest, pSource);
    }
}

void* sub_00000001407D2ED0(); // 0x00000001407D2ED0
void sub_00000001402BCE40(SeqInfo**,size_t); // 0x00000001402BCE40
// Codex00659C60 MonsterTbls.cpp; retail per-version rows and sequence table offsets from supported brief.
// 0x00000001402BA840
void DATATBLS_LoadMonSeqTxt(uint8_t nVersion) {
 D2_ASSERT(nVersion>=1&&nVersion<=3);
 auto* tables=g_0000000141E14C40[nVersion].pDataTables;
 D2BinFieldStrc pTbl[]={
 {"sequence",17,0,0,&tables->seqLink},{"mode",13,0,2,&tables->modeLink},
 {"frame",4,0,3,nullptr},{"dir",4,0,4,nullptr},{"event",4,0,5,nullptr},{"end",0,0,0,nullptr}};
 tables->seqLink=sub_00000001407D2ED0();
 D2VectorStrc rows;
 D2TxtCallbackStrc callback={g_000000014172A430,&rows};
 sub_00000001402492B0(nVersion,"monseq","monseq","monseq",pTbl,6,&callback);
 D2VectorStrc result;
 sub_00000001402BDDE0(&result,&rows);
 VECTOR_Free(&rows);
 VECTOR_MoveAssign(&tables->tLvlMaze,&result);
 if(!(result.nCapacity&0x8000000000000000ull))sub_0000000140BB4BD0()->Free(result.pData);
 if(tables->tLvlMaze.nSize) {
 auto* p=(SeqRow*)tables->tLvlMaze.pData;
 sub_00000001402BCE40(&tables->info,(size_t)(int)(p[tables->tLvlMaze.nSize-1].sequence+1));
 p=(SeqRow*)tables->tLvlMaze.pData;
 auto* end=p+tables->tLvlMaze.nSize;
 for(;p!=end;++p){
 auto n=p->sequence;
 if(!tables->info[n].first)tables->info[n].first=p;
 ++tables->info[n].seqFrames;
 ++tables->info[n].frames;
 tables->info[n].rate=256;
 }
 }
}



