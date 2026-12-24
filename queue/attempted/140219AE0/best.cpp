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
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct D2BinFieldStrc
{
    const char* szFieldName;
    int nFieldType; int nFieldLength;
    // Actual plain32B schema; earlier selected qualifiers removed.
    Size nFieldOffset;
    void* pLinkField;
};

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

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140220B40

struct D2TxtRowCallback{struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}};

extern void* gpRowFunctorVTable[];   // 0x000000014163BE20

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable,
                         D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60

struct Code { char code[4]; int id; };
struct Linker { Code* data; Size count; };
struct Item { char gap[0xF8]; int gem; char rest[0x1C0-0xFC]; };
struct Gem { char before[0x28]; int item; unsigned short string; char rest[0xC0-0x2E]; };
struct D2DataTables {
 char gap[0x258]; Linker* linker;
 char gap2[0x15C0-0x260]; Item* items;
 char gap3[0x1678-0x15C8]; D2TxtRowVector tTable;
};
// iblis: differs known16B Key readonly physical-reference ABI; actual32B Result remains complete.
struct sub_0000000140477D10_Key{void*pFirst;void*pSecond;__forceinline sub_0000000140477D10_Key(const char*p){Size length=*p?strlen(p):0;pFirst=(void*)p;pSecond=(void*)length;}};
struct sub_0000000140477D10_Entry { char gap[0x18]; unsigned short nValue; };
struct sub_0000000140477D10_Result { sub_0000000140477D10_Entry* pEntry; void* pNode; void* gap[2]; };
struct sub_0000000140477D10_Table { char gap[0x20]; sub_0000000140477D10_Result Find(const sub_0000000140477D10_Key& key); // 0x0000000140478500
};
extern bool g_0000000141DEBF76; // 0x0000000141DEBF76
extern sub_0000000140477D10_Table g_000000014190A3C0; // 0x000000014190A3C0
extern sub_0000000140477D10_Table g_000000014190A3E0; // 0x000000014190A3E0
extern unsigned short g_000000014189F6E4; // 0x000000014189F6E4
struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}
void sub_0000000140214F40(unsigned char version,const char* text,void* out,int row); // 0x0000000140214F40
void sub_0000000140214E40(unsigned char version,const char* text,void* out,int row); // 0x0000000140214E40
// iblis: differs source-known schema callback physical signature; implementation remains opaque.

// 0x0000000140219AE0
void DATATBLS_LoadGemsTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] = {
      { "name", 1,31,0,nullptr },
      { "letter",1,5,32,nullptr },
      { "code",11,0,40,&pDataTables->linker },
      { "transform",4,0,47,nullptr },
      { "weaponmod1code",28,0,48,reinterpret_cast<void*>(sub_0000000140214F40) },
      { "weaponmod1param",28,0,52,reinterpret_cast<void*>(sub_0000000140214E40) },
      { "weaponmod1min",2,0,56,nullptr },
      { "weaponmod1max",2,0,60,nullptr },
      { "weaponmod2code",28,0,64,reinterpret_cast<void*>(sub_0000000140214F40) },
      { "weaponmod2param",28,0,68,reinterpret_cast<void*>(sub_0000000140214E40) },
      { "weaponmod2min",2,0,72,nullptr },
      { "weaponmod2max",2,0,76,nullptr },
      { "weaponmod3code",28,0,80,reinterpret_cast<void*>(sub_0000000140214F40) },
      { "weaponmod3param",28,0,84,reinterpret_cast<void*>(sub_0000000140214E40) },
      { "weaponmod3min",2,0,88,nullptr },
      { "weaponmod3max",2,0,92,nullptr },
      { "helmmod1code",28,0,96,reinterpret_cast<void*>(sub_0000000140214F40) },
      { "helmmod1param",28,0,100,reinterpret_cast<void*>(sub_0000000140214E40) },
      { "helmmod1min",2,0,104,nullptr },
      { "helmmod1max",2,0,108,nullptr },
      { "helmmod2code",28,0,112,reinterpret_cast<void*>(sub_0000000140214F40) },
      { "helmmod2param",28,0,116,reinterpret_cast<void*>(sub_0000000140214E40) },
      { "helmmod2min",2,0,120,nullptr },
      { "helmmod2max",2,0,124,nullptr },
      { "helmmod3code",28,0,128,reinterpret_cast<void*>(sub_0000000140214F40) },
      { "helmmod3param",28,0,132,reinterpret_cast<void*>(sub_0000000140214E40) },
      { "helmmod3min",2,0,136,nullptr },
      { "helmmod3max",2,0,140,nullptr },
      { "shieldmod1code",28,0,144,reinterpret_cast<void*>(sub_0000000140214F40) },
      { "shieldmod1param",28,0,148,reinterpret_cast<void*>(sub_0000000140214E40) },
      { "shieldmod1min",2,0,152,nullptr },
      { "shieldmod1max",2,0,156,nullptr },
      { "shieldmod2code",28,0,160,reinterpret_cast<void*>(sub_0000000140214F40) },
      { "shieldmod2param",28,0,164,reinterpret_cast<void*>(sub_0000000140214E40) },
      { "shieldmod2min",2,0,168,nullptr },
      { "shieldmod2max",2,0,172,nullptr },
      { "shieldmod3code",28,0,176,reinterpret_cast<void*>(sub_0000000140214F40) },
      { "shieldmod3param",28,0,180,reinterpret_cast<void*>(sub_0000000140214E40) },
      { "shieldmod3min",2,0,184,nullptr },
      { "shieldmod3max",2,0,188,nullptr },
      { "end",0,0,0,nullptr }
    };

    D2TxtRowVector* pTarget; // actual published vector pointer persists through both postpasses.
    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable,&tRows);
        DATATBLS_CompileTxt(nDataSet, "gems", "gems", "gems", pTbl, 0xC0, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom(&tResult, &tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        pTarget = &pDataTables->tTable;
        if (pTarget != &tResult)
        {
            if (pTarget->nCapacity >= 0)
            {
                void* pMemory = pTarget->pData;
                IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
                pAllocator->pVTable->pfFree(pAllocator, pMemory);
                pTarget->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom(pTarget, &tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, tResult.pData);
        }
    }
    Gem* first=static_cast<Gem*>(pTarget->pData);
    Gem* last=first+pTarget->nSize;
    // non-original: initialized fallback buffer avoids an indeterminate read for invalid item references.
    char reference[5]={};
    if(first!=last) {
      auto table=g_0000000141DEBF76 ? &g_000000014190A3C0 : &g_000000014190A3E0;
      unsigned short fallback=g_000000014189F6E4;
      for(Gem* gem=first;gem!=last;++gem) {
        int id=gem->item;
        Linker* linker=pDataTables->linker;
        if(id>=0 && Size(id)<linker->count) {
          Code* code=linker->data; Code* end=code+linker->count;
          while(code!=end && code->id!=id)++code;
          if(code!=end) {
            for(int j=0;j<4;++j)reference[j]=code->code[j]==' '?0:code->code[j];
            reference[4]=0;
          }
        }
        sub_0000000140477D10_Key key(reference);
        auto result=table->Find(key);
        gem->string=result.pEntry?result.pEntry->nValue:fallback;
      }
    }
    for(Size i=0;i<pTarget->nSize;++i) {
      pDataTables->items[i].gem=-1;
      int id=static_cast<Gem*>(pTarget->pData)[i].item;
      if(id>=0)pDataTables->items[id].gem=static_cast<int>(i);
    }

}



