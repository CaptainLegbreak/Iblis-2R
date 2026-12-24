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
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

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


// Actual40B inline capacity with16B active functor; actual vector-before-vtable binding.
struct D2TxtRowCallback {
 struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void* aInlineData[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x0000000141640190

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60

// Complete primaryMonsterTbls2103 Hireling loader; modern76field schema/336B record independently corroborated by current caller.
struct HirelingRow{unsigned short wVersion,pad02;int nId;unsigned char prefix[0xEC-8];char szNameFirst[48],szNameLast[48];unsigned short wNameFirst,wNameLast;};
static_assert(sizeof(HirelingRow)==336,"actual record stride");
struct D2DataTables{unsigned char before[0x18];void*charClassLink;unsigned char gap[0x558-0x20];D2TxtRowVector hirelings;int nHirelingIds[2][256];unsigned char gap2[0x1200-0xD70];void*skillsLink;};
struct D2DataTablesSlotStrc{D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
void sub_0000000140276E60(D2TxtRowVector*,D2TxtRowVector*); // 0x0000000140276E60
unsigned short sub_00000001401F88B0(const char*); // 0x00000001401F88B0
__forceinline void FreeVector(D2TxtRowVector*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);v->pData=nullptr;}}
__forceinline HirelingRow& RecordAt(D2TxtRowVector*rows,Size i){return ((HirelingRow*)rows->pData)[i];}
// Proven full32B Find result and16B key from matched4C3BF0 and independentlyexact23D9F0; never an8B Entry** output.
inline Size StringLength(const char*text){Size n;if(*text)n=strlen(text);else n=0;return n;}
struct sub_0000000140477D10_Key{void*pFirst;void*pSecond;sub_0000000140477D10_Key(const char*text){pFirst=(void*)text;pSecond=(void*)StringLength(text);}};
// Non-original pointer-sized length view retains the canonical two-word key ABI.
struct sub_0000000140477D10_Entry{char aUnk00[0x18];unsigned short nValue;};
struct sub_0000000140477D10_Result{sub_0000000140477D10_Entry*pEntry;void*pNode;void*aUnk10[2];};
static_assert(sizeof(sub_0000000140477D10_Result)==32,"proven result extent");
struct sub_0000000140477D10_Table{
 char aUnk00[0x20];
 sub_0000000140477D10_Result Find(const sub_0000000140477D10_Key&key); // 0x0000000140478500
// iblis: differs explicit read-only key reference physicalR8 view: same16B by-value/keypointer ABI, local unusedafterFind, no callee purity/clobber/body claim.
};
extern bool g_0000000141DEBF76; // 0x0000000141DEBF76
extern sub_0000000140477D10_Table g_000000014190A3C0; // 0x000000014190A3C0
extern sub_0000000140477D10_Table g_000000014190A3E0; // 0x000000014190A3E0
extern unsigned short g_000000014189F6E4; // 0x000000014189F6E4
__forceinline unsigned short FindId(sub_0000000140477D10_Table*table,const sub_0000000140477D10_Key&key,unsigned short fallback){auto result=table->Find(key);return result.pEntry?result.pEntry->nValue:fallback;}
// 0x000000014026CCD0
void sub_000000014026CCD0(unsigned char version){
 auto tables=DATATBLS_GetDataTables(version);
 D2BinFieldStrc fields[]={
 {"version",3,0,0,nullptr},
 {"id",2,0,4,nullptr},
 {"class",2,0,8,nullptr},
 {"act",2,0,12,nullptr},
 {"difficulty",2,0,16,nullptr},
 {"seller",2,0,20,nullptr},
 {"gold",2,0,24,nullptr},
 {"level",2,0,28,nullptr},
 {"namefirst",1,48,236,nullptr},
 {"namelast",1,48,284,nullptr},
 {"exp/lvl",2,0,32,nullptr},
 {"hp",2,0,36,nullptr},
 {"hp/lvl",2,0,40,nullptr},
 {"defense",2,0,44,nullptr},
 {"def/lvl",2,0,48,nullptr},
 {"str",2,0,52,nullptr},
 {"str/lvl",2,0,56,nullptr},
 {"dex",2,0,60,nullptr},
 {"dex/lvl",2,0,64,nullptr},
 {"ar",2,0,68,nullptr},
 {"ar/lvl",2,0,72,nullptr},
 {"dmg-min",2,0,76,nullptr},
 {"dmg-max",2,0,80,nullptr},
 {"dmg/lvl",2,0,84,nullptr},
 {"ResistFire",2,0,88,nullptr},
 {"ResistFire/Lvl",2,0,92,nullptr},
 {"ResistCold",2,0,96,nullptr},
 {"ResistCold/Lvl",2,0,100,nullptr},
 {"ResistLightning",2,0,104,nullptr},
 {"ResistLightning/Lvl",2,0,108,nullptr},
 {"ResistPoison",2,0,112,nullptr},
 {"ResistPoison/Lvl",2,0,116,nullptr},
 {"hiredesc",24,0,234,(void*)sub_00000001401F88B0},
 {"defaultchance",2,0,120,nullptr},
 {"skill1",21,0,144,&tables->skillsLink},
 {"mode1",4,0,216,nullptr},
 {"chance1",2,0,168,nullptr},
 {"chanceperlvl1",2,0,192,nullptr},
 {"level1",4,0,222,nullptr},
 {"lvlperlvl1",4,0,228,nullptr},
 {"skill2",21,0,148,&tables->skillsLink},
 {"mode2",4,0,217,nullptr},
 {"chance2",2,0,172,nullptr},
 {"chanceperlvl2",2,0,196,nullptr},
 {"level2",4,0,223,nullptr},
 {"lvlperlvl2",4,0,229,nullptr},
 {"skill3",21,0,152,&tables->skillsLink},
 {"mode3",4,0,218,nullptr},
 {"chance3",2,0,176,nullptr},
 {"chanceperlvl3",2,0,200,nullptr},
 {"level3",4,0,224,nullptr},
 {"lvlperlvl3",4,0,230,nullptr},
 {"skill4",21,0,156,&tables->skillsLink},
 {"mode4",4,0,219,nullptr},
 {"chance4",2,0,180,nullptr},
 {"chanceperlvl4",2,0,204,nullptr},
 {"level4",4,0,225,nullptr},
 {"lvlperlvl4",4,0,231,nullptr},
 {"skill5",21,0,160,&tables->skillsLink},
 {"mode5",4,0,220,nullptr},
 {"chance5",2,0,184,nullptr},
 {"chanceperlvl5",2,0,208,nullptr},
 {"level5",4,0,226,nullptr},
 {"lvlperlvl5",4,0,232,nullptr},
 {"skill6",21,0,164,&tables->skillsLink},
 {"mode6",4,0,221,nullptr},
 {"chance6",2,0,188,nullptr},
 {"chanceperlvl6",2,0,212,nullptr},
 {"level6",4,0,227,nullptr},
 {"lvlperlvl6",4,0,233,nullptr},
 {"HiringMaxLevelDifference",2,0,124,nullptr},
 {"resurrectcostmultiplier",2,0,128,nullptr},
 {"resurrectcostdivisor",2,0,132,nullptr},
 {"resurrectcostmax",2,0,136,nullptr},
 {"equivalentcharclass",13,0,140,&tables->charClassLink},
 {"end",0,0,0,nullptr},
 };
 D2TxtRowVector*target;
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpRowFunctorVTable,&rows);
 DATATBLS_CompileTxt(version,"hireling","hireling","hireling",fields,336,&callback);
 D2TxtRowVector result;sub_0000000140276E60(&result,&rows);FreeVector(&rows);
 target=&tables->hirelings;if(target!=&result){FreeVector(target);sub_0000000140276E60(target,&result);}
 if(!(result.nCapacity&0x8000000000000000)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
 for(int i=0;i<256;++i){tables->nHirelingIds[0][i]=-1;tables->nHirelingIds[1][i]=-1;}
 if(tables->hirelings.nSize>0){
 auto strings=g_0000000141DEBF76?&g_000000014190A3C0:&g_000000014190A3E0;unsigned short fallback=g_000000014189F6E4;
 for(Size i=0;i<tables->hirelings.nSize;++i){
 sub_0000000140477D10_Key firstKey(RecordAt(target,i).szNameFirst);auto firstId=FindId(strings,firstKey,fallback);RecordAt(target,i).wNameFirst=firstId;
 sub_0000000140477D10_Key lastKey(RecordAt(target,i).szNameLast);auto lastId=FindId(strings,lastKey,fallback);RecordAt(target,i).wNameLast=lastId;
 // The actual modern loader retains these three retail validations unconditionally for every dataset.
 D2_ASSERT(RecordAt(target,i).wNameFirst>0);
 D2_ASSERT(RecordAt(target,i).wNameLast>RecordAt(target,i).wNameFirst);
 D2_ASSERT(RecordAt(target,i).nId<256);
 if(RecordAt(target,i).nId<256){int expansion=RecordAt(target,i).wVersion>=100;int id=RecordAt(target,i).nId;if(tables->nHirelingIds[expansion][id]<0)tables->nHirelingIds[expansion][id]=(int)i;}
 }
 }
}
