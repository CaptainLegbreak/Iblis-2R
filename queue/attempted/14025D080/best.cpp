#include "D2Assert.h"
using Size = unsigned long long;
extern "C" Size strlen(const char* szString);

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVtbl;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

// Actual32B typed schema from complete supported modern loader source.
struct D2BinFieldStrc{const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140266690

// Actual40B inline capacity with16B active functor; actual vector-before-vtable binding.
struct D2TxtRowCallback {
 struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void* aInlineData[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x0000000141728208

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

inline unsigned long long Length_14023D9F0(const char*);
struct sub_00000001404C3BF0_Key
{
    // Supported StringView construction boundary over the same16B data/length words; pointer-sized length physicalview labelled non-original.
    sub_00000001404C3BF0_Key(const char* text){pFirst=(void*)text;pSecond=(void*)Length_14023D9F0(text);}
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};

struct sub_00000001404C3BF0_Entry
{
    char aUnk00[0x18];
    unsigned short nValue;   // 0x18
};

struct sub_00000001404C3BF0_Result
{
    sub_00000001404C3BF0_Entry* pEntry;   // 0x00
    void* pNode;                          // 0x08
    void* aUnk10[2];                      // 0x10
};

struct sub_00000001404C3BF0_Table
{
    char aUnk00[0x20];
    sub_00000001404C3BF0_Result Find(const sub_00000001404C3BF0_Key& tKey);   // 0x00000001404C4480
    // iblis: differs non-original read-only lookup key reference view: Win64 both16B by-value and const-reference pass the same R8 pointer; key is local and unused after Find. No callee body or immutable-memory/clobber claim.
};

extern bool g_0000000141EDB11E;   // 0x0000000141EDB11E
extern sub_00000001404C3BF0_Table g_00000001419F95B0;   // 0x00000001419F95B0
extern sub_00000001404C3BF0_Table g_00000001419F95D0;   // 0x00000001419F95D0
extern "C" unsigned long long strlen(const char*);
// Actual supported93847 StringLength helper shape from completeRunes/CharStats source: zero only in the empty arm, standardstrlen otherwise.
inline unsigned long long Length_14023D9F0(const char* text){unsigned long long n;if(*text)n=strlen(text);else n=0;return n;}


// Full primary ItemTbls929 UniqueItems loader; current 73-field/348-byte schema and postpass independently corroborated.
// The expression callback remains ADDRESSONLY: no body, callable ABI, purity or clobber asserted.
extern char DropConditionParser; // 0x00000001402C2240
void PropertyParser(unsigned char,const char*,void*,int); // 0x000000014025BE40
void ParamParser(unsigned char,const char*,void*,int); // 0x000000014025BD40
void* CreateLinker(); // 0x00000001407D2ED0
int AddLinkRecord(void*,const char*,int); // 0x00000001407D3330
struct UniqueRow{unsigned short id;char name[32];unsigned short stringId;char tail[348-36];};
static_assert(sizeof(UniqueRow)==348,"current row extent");
struct D2DataTables{char toSounds[0x530];void*sounds;char toColors[0xDA0-0x538];void*colors;char toUnique[0x13E0-0xDA8];void*uniqueLinker;D2TxtRowVector unique;};
struct D2DataTablesSlotStrc{D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
__forceinline void FreeVector(D2TxtRowVector*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);v->pData=nullptr;}}
inline void ValidateUniqueCount(Size count){D2_ASSERT(count<32767);}
// 0x000000014025D080
void sub_000000014025D080(unsigned char version){
 auto tables=GetTables(version);
 D2BinFieldStrc fields[]={
 {"index",1,31,2,nullptr},
 {"version",3,0,36,nullptr},
 {"disabled",29,2,44,nullptr},
 {"spawnable",29,0,44,nullptr},
 {"disableChronicle",29,3,44,nullptr},
 {"DropConditionCalc",28,0,144,&DropConditionParser},
 {"firstLadderSeason",3,0,140,nullptr},
 {"lastLadderSeason",3,0,142,nullptr},
 {"code",9,0,40,nullptr},
 {"rarity",3,0,52,nullptr},
 {"lvl",3,0,56,nullptr},
 {"lvl req",3,0,58,nullptr},
 {"nolimit",29,1,44,nullptr},
 {"carry1",2,0,48,nullptr},
 {"chrtransform",13,0,60,&tables->colors},
 {"invtransform",13,0,61,&tables->colors},
 {"flippyfile",1,31,62,nullptr},
 {"invfile",1,31,94,nullptr},
 {"cost mult",2,0,128,nullptr},
 {"cost add",2,0,132,nullptr},
 {"dropsound",22,0,136,&tables->sounds},
 {"dropsfxframe",4,0,148,nullptr},
 {"usesound",22,0,138,&tables->sounds},
 {"prop1",28,0,152,(void*)PropertyParser},
 {"par1",28,0,156,(void*)ParamParser},
 {"min1",2,0,160,nullptr},
 {"max1",2,0,164,nullptr},
 {"prop2",28,0,168,(void*)PropertyParser},
 {"par2",28,0,172,(void*)ParamParser},
 {"min2",2,0,176,nullptr},
 {"max2",2,0,180,nullptr},
 {"prop3",28,0,184,(void*)PropertyParser},
 {"par3",28,0,188,(void*)ParamParser},
 {"min3",2,0,192,nullptr},
 {"max3",2,0,196,nullptr},
 {"prop4",28,0,200,(void*)PropertyParser},
 {"par4",28,0,204,(void*)ParamParser},
 {"min4",2,0,208,nullptr},
 {"max4",2,0,212,nullptr},
 {"prop5",28,0,216,(void*)PropertyParser},
 {"par5",28,0,220,(void*)ParamParser},
 {"min5",2,0,224,nullptr},
 {"max5",2,0,228,nullptr},
 {"prop6",28,0,232,(void*)PropertyParser},
 {"par6",28,0,236,(void*)ParamParser},
 {"min6",2,0,240,nullptr},
 {"max6",2,0,244,nullptr},
 {"prop7",28,0,248,(void*)PropertyParser},
 {"par7",28,0,252,(void*)ParamParser},
 {"min7",2,0,256,nullptr},
 {"max7",2,0,260,nullptr},
 {"prop8",28,0,264,(void*)PropertyParser},
 {"par8",28,0,268,(void*)ParamParser},
 {"min8",2,0,272,nullptr},
 {"max8",2,0,276,nullptr},
 {"prop9",28,0,280,(void*)PropertyParser},
 {"par9",28,0,284,(void*)ParamParser},
 {"min9",2,0,288,nullptr},
 {"max9",2,0,292,nullptr},
 {"prop10",28,0,296,(void*)PropertyParser},
 {"par10",28,0,300,(void*)ParamParser},
 {"min10",2,0,304,nullptr},
 {"max10",2,0,308,nullptr},
 {"prop11",28,0,312,(void*)PropertyParser},
 {"par11",28,0,316,(void*)ParamParser},
 {"min11",2,0,320,nullptr},
 {"max11",2,0,324,nullptr},
 {"prop12",28,0,328,(void*)PropertyParser},
 {"par12",28,0,332,(void*)ParamParser},
 {"min12",2,0,336,nullptr},
 {"max12",2,0,340,nullptr},
 {"diablocloneweight",2,0,344,nullptr},
 {"end",0,0,0,nullptr},
 };
 tables->uniqueLinker=CreateLinker();
 D2TxtRowVector*target;
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpRowFunctorVTable,&rows);
 DATATBLS_CompileTxt(version,"UniqueItems","UniqueItems","UniqueItems",fields,348,&callback);
 D2TxtRowVector result;D2TxtRowVector_MoveFrom(&result,&rows);FreeVector(&rows);
 target=&tables->unique;if(target!=&result){FreeVector(target);D2TxtRowVector_MoveFrom(target,&result);}
 if(!(result.nCapacity&0x8000000000000000)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
 ValidateUniqueCount(tables->unique.nSize);
 for(Size i=0;i<GetTables(version)->unique.nSize;++i){
 auto row=((UniqueRow*)target->pData)+i;row->id=(unsigned short)i;
 AddLinkRecord(tables->uniqueLinker,row->name,0);
 sub_00000001404C3BF0_Key key(row->name);
 auto stringTable=g_0000000141EDB11E?&g_00000001419F95B0:&g_00000001419F95D0;
 auto found=stringTable->Find(key);
 row->stringId=found.pEntry?found.pEntry->nValue:5383;
 }
}

