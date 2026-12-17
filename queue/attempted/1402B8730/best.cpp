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

struct MonType {short type,equiv[3],plural,element;};
struct D2DataTablesStrc {char before[0x78];void* elementLink;char gap[0x1420-0x80];void* typeLink;D2VectorStrc tLvlMaze;D2VectorStrc bits;int words;};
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
void sub_00000001402670A0(D2VectorStrc* pDest, D2VectorStrc* pSource);   // 0x00000001402670A0
void sub_00000001404C4480(void* pTable, D2StringTableEntryStrc** ppEntry, D2StringViewStrc* pKey);   // 0x00000001404C4480
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40
extern const void* const g_0000000141728298[];   // 0x0000000141728298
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
        sub_00000001402670A0(pDest, pSource);
    }
}

void* sub_00000001407D2ED0(); // 0x00000001407D2ED0
int ParseString(void*,char*,int*,int); // 0x000000014023D9F0
void sub_000000014024C0F0(D2VectorStrc*,size_t); // 0x000000014024C0F0
extern unsigned masks[]; // 0x000000014165ABB0
// Non-original scalar array view for canonical resize; same24-byte fields.
inline bool Nested(D2DataTablesStrc* tables,int first,int second) {
 if(second<=0)return false;
 if(first<=0 || (size_t)first>=tables->tLvlMaze.nSize)return false;
 int parents[129];
 parents[0]=first;
 size_t count=1;
 do {
 int value=parents[--count];
 if(second==value)return true;
 if((size_t)value>=tables->tLvlMaze.nSize||count>124)return false;
 auto* p=(MonType*)tables->tLvlMaze.pData+value;
 if(p->equiv[0]>0){parents[count++]=p->equiv[0];if(p->equiv[1]){parents[count++]=p->equiv[1];if(p->equiv[2])parents[count++]=p->equiv[2];}}
 }while(count);
 return false;
}
// Codex00658520 and CheckNestedMonsterTypes available D2MOO reference, adapted to supported retail offsets.
// 0x00000001402B8730
void DATATBLS_LoadMonTypeTxt(uint8_t nVersion) {
 D2_ASSERT(nVersion>=1&&nVersion<=3);
 auto* tables=g_0000000141E14C40[nVersion].pDataTables;
 // Non-original volatile initialization view preserves each observed scalar schema store.
 D2BinFieldStrc pTbl[7];
 volatile D2BinFieldStrc* schema=pTbl;
 schema[0].szFieldName="type"; schema[0].nFieldType=17; schema[0].nFieldOffset=0; schema[0].pLinkField=&tables->typeLink;
 schema[1].szFieldName="equiv1"; schema[1].nFieldType=22; schema[1].nFieldOffset=2; schema[1].pLinkField=&tables->typeLink;
 schema[2].szFieldName="equiv2"; schema[2].nFieldType=22; schema[2].nFieldOffset=4; schema[2].pLinkField=&tables->typeLink;
 schema[3].szFieldName="equiv3"; schema[3].nFieldType=22; schema[3].nFieldOffset=6; schema[3].pLinkField=&tables->typeLink;
 schema[4].szFieldName="strplur"; schema[4].nFieldType=24; schema[4].nFieldOffset=8; schema[4].pLinkField=(void*)ParseString;
 schema[5].szFieldName="element"; schema[5].nFieldType=13; schema[5].nFieldOffset=10; schema[5].pLinkField=&tables->elementLink;
 schema[6].szFieldName="end"; schema[6].nFieldType=0; schema[6].nFieldOffset=0; schema[6].pLinkField=nullptr;

 tables->typeLink=sub_00000001407D2ED0();
 D2VectorStrc rows; D2TxtCallbackStrc callback={g_0000000141728298,&rows};
 sub_00000001402492B0(nVersion,"MonType","MonType","MonType",pTbl,12,&callback);
 D2VectorStrc result;sub_00000001402670A0(&result,&rows);
 VECTOR_Free(&rows);VECTOR_MoveAssign(&tables->tLvlMaze,&result);
 if(!(result.nCapacity&0x8000000000000000ull))sub_0000000140BB4BD0()->Free(result.pData);
 tables->words=(int)((tables->tLvlMaze.nSize+31)>>5);
 sub_000000014024C0F0(&tables->bits,(size_t)tables->words*tables->tLvlMaze.nSize);
 for(size_t i=0;i<tables->tLvlMaze.nSize;++i){
 auto* bits=(unsigned*)tables->bits.pData+tables->words*i;
 for(size_t j=0;j<tables->tLvlMaze.nSize;++j){
 if(Nested(g_0000000141E14C40[nVersion].pDataTables,(int)i,(int)j))bits[j>>5]|=masks[j&31];
 }
 }
}
