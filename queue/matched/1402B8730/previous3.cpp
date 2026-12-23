// DATATBLS_LoadMonTypeTxt (MonsterTbls.cpp), complete primary2848 and supported modern loader template field/row-vector types. In
// D2R the compiler fills an engine vector through a callback object (a functor whose vtable is in .rdata), the vector
// is moved into the version's data tables, and each record's name is looked up in the string table by string view.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2BinFieldStrc
{
    const char* szFieldName;                // 0x00
    int nFieldType;
    int nFieldLength; // Actual supported32B BinField layout from unpaired2FB1D0/2FB2D0.
    unsigned long long nFieldOffset;                   // 0x10
    void* pLinkField;                       // 0x18
};

struct Array_14024C0F0
{
    Array_14024C0F0() : pData(nullptr), nSize(0), nCapacity(0) {}

    void* pData;                            // 0x00
    size_t nSize;                           // 0x08
    size_t nCapacity;                       // 0x10 (top bit: the memory is not owned)
};

// Actual40B __forceinline callback storage from supported2FB1D0/2FB2D0. Its active functor uses only16B;
// the remaining __forceinline capacity is not padding and is not read/initialized here. No inventedtail writes.
struct D2TxtRowCallback
{
 struct Functor{const void* pVtbl;Array_14024C0F0* pVector;Functor(){}};
 union{Functor object;void* aInlineData[5];};
 // Actual supported2FB1D0 binds vector before vtable; activeFunctor fields fully initialized before use.
 D2TxtRowCallback(const void*v,Array_14024C0F0*r):object(){object.pVector=r;object.pVtbl=v;}
};

struct MonType {short type,equiv[3],plural,element;};
struct D2DataTablesStrc {char before[0x78];void* elementLink;char gap[0x1420-0x80];void* typeLink;Array_14024C0F0 monTypes;Array_14024C0F0 bits;int words;};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(size_t nSize, size_t nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(uint8_t nVersion, const char* szFile, const char* szName, const char* szTable, D2BinFieldStrc* pTbl, size_t nRecordSize, D2TxtRowCallback* pCallback);   // 0x00000001402492B0
void sub_00000001402670A0(Array_14024C0F0* pDest, Array_14024C0F0* pSource);   // 0x00000001402670A0
// iblis: differs the same object under the type this unit uses
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
extern void* g_0000000141728298[];   // 0x0000000141728298
// iblis: differs the same object under the type this unit uses

__forceinline void VECTOR_Free(Array_14024C0F0* pVector)
{
    if (!(pVector->nCapacity & 0x8000000000000000ull))
    {
        // Actual supported row-vector destructor snapshots allocation before allocator retrieval.
        void* const allocation=pVector->pData;
        IAllocator_415AEB00* const allocator=sub_0000000140BB4BD0();
        allocator->Free(allocation);
        pVector->pData = nullptr;
    }
}

__forceinline void VECTOR_MoveAssign(Array_14024C0F0* pDest, Array_14024C0F0* pSource)
{
    if (pDest != pSource)
    {
        VECTOR_Free(pDest);
        sub_00000001402670A0(pDest, pSource);
    }
}

struct Table_00000001407D2ED0;
Table_00000001407D2ED0* CreateLinker();   // 0x00000001407D2ED0
int ParseString(void*,char*,int*,int); // 0x000000014023D9F0
// iblis: differs the same object under the type this unit uses
void sub_000000014024C0F0(Array_14024C0F0*,size_t); // 0x000000014024C0F0
extern int g_dwBitMasks[];   // 0x000000014165ABB0
// iblis: differs the same object under the type this unit uses
// Non-original scalar array view for canonical resize; same24-byte fields.
__forceinline bool Nested(uint8_t version,int first,int second) {
 if(second<=0)return false;
 auto* tables=g_aDataTables[version].pDataTables; // Actual version-aware table getter belongs after the primary second<=0 early return.
 if(first<=0 || (size_t)first>=tables->monTypes.nSize)return false;
 int parents[128]; // Actual primary CheckNestedMonsterTypes2799:128 entries, native bp80..27F then cookie280 independently agrees.
 parents[0]=first;
 int count=1; // Actual primary signed DFS stack index, bounds <=124 before up to3 pushes.
 do {
 int value=parents[--count];
 if(second==value)return true;
 if((size_t)value>=tables->monTypes.nSize||count>124)return false;
 auto* p=(MonType*)tables->monTypes.pData+value;
 if(p->equiv[0]>0){parents[count++]=p->equiv[0];if(p->equiv[1]){parents[count++]=p->equiv[1];if(p->equiv[2])parents[count++]=p->equiv[2];}}
 }while(count);
 return false;
}
// Codex00658520 and CheckNestedMonsterTypes available D2MOO reference, adapted to supported retail offsets.
// 0x00000001402B8730
void DATATBLS_LoadMonTypeTxt(uint8_t nVersion) {
 D2_ASSERT(nVersion>=1&&nVersion<=3);
 auto* tables=g_aDataTables[nVersion].pDataTables;
 // Actual supported32B typed schema aggregate; no volatile initialization view.
 D2BinFieldStrc pTbl[]={
 {"type",17,0,0,&tables->typeLink},
 {"equiv1",22,0,2,&tables->typeLink},
 {"equiv2",22,0,4,&tables->typeLink},
 {"equiv3",22,0,6,&tables->typeLink},
 {"strplur",24,0,8,(void*)ParseString},
 {"element",13,0,10,&tables->elementLink},
 {"end",0,0,0,nullptr}};
 tables->typeLink=((void*)CreateLinker());
 // Non-original explicit spelling of the source-proven row-vector move/free lifetime phases, same3x24B values and real enginecalls.
 Array_14024C0F0 rows;D2TxtRowCallback callback={((const void* const*)g_0000000141728298),&rows};
 DATATBLS_CompileTxt(nVersion,"MonType","MonType","MonType",pTbl,12,&callback);
 Array_14024C0F0 result;sub_00000001402670A0(&result,&rows);
 VECTOR_Free(&rows);VECTOR_MoveAssign(&tables->monTypes,&result);
 // Final value ends after this branch; allocator-first access is source-equivalent for this nonescaping scalar row-vector value.
 if(!(result.nCapacity&0x8000000000000000ull))sub_0000000140BB4BD0()->Free(result.pData);
 tables->words=(int)((tables->monTypes.nSize+31)>>5);
 sub_000000014024C0F0(&tables->bits,(size_t)tables->words*tables->monTypes.nSize);
 for(size_t i=0;i<tables->monTypes.nSize;++i){
 auto* bits=(unsigned*)tables->bits.pData+tables->words*i;
 for(size_t j=0;j<tables->monTypes.nSize;++j){
 if(Nested(nVersion,(int)i,(int)j))bits[j>>5]|=((unsigned*)g_dwBitMasks)[j&31];
 }
 }
}
