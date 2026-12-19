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
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

struct D2BinFieldStrc
{
    const char* szFieldName;
    int nFieldType; int nFieldLength;
    // non-original: selected volatile schema stores preserve the observed scalar initialization.
    volatile Size nFieldOffset;
    void* volatile pLinkField;
};

struct D2TxtRowVector;
void D2TxtRowVector_MoveFrom(D2TxtRowVector*, D2TxtRowVector*); // 0x0000000140267A20
struct D2TxtRowVector {
 void* pData; Size nSize; long long nCapacity;
 __forceinline D2TxtRowVector():pData(nullptr),nSize(0),nCapacity(0){}
 __forceinline D2TxtRowVector(D2TxtRowVector&& other):pData(nullptr),nSize(0),nCapacity(0){D2TxtRowVector_MoveFrom(this,&other);}
 __forceinline ~D2TxtRowVector(){
  if(!(nCapacity&0x8000000000000000)) {
   void* memory=pData; auto allocator=FOG_GetAllocator(); allocator->pVTable->pfFree(allocator,memory);pData=nullptr;
  }
 }
 __forceinline D2TxtRowVector& operator=(D2TxtRowVector&& other){
  if(this!=&other){
   if(nCapacity>=0){void* memory=pData;auto allocator=FOG_GetAllocator();allocator->pVTable->pfFree(allocator,memory);pData=nullptr;}
   D2TxtRowVector_MoveFrom(this,&other);
  }return *this;
 }
};

struct D2TxtRowCallback
{
    union
    {
        void* aInlineData[5];
        unsigned long long nTaggedObject;
    };
};

extern void* gpRowFunctorVTable[];   // 0x0000000141728148

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable,
                         D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

struct Code { char code[4]; int id; };
struct Linker { Code* data; Size count; };
struct Item { char gap[0xF8]; int gem; char rest[0x1C0-0xFC]; };
struct Gem { char before[0x28]; int item; unsigned short string; char rest[0xC0-0x2E]; };
struct D2DataTables {
 char gap[0x258]; Linker* linker;
 char gap2[0x15C0-0x260]; Item* items;
 char gap3[0x1678-0x15C8]; D2TxtRowVector tTable;
};
struct sub_00000001404C3BF0_Key { void* pFirst; void* pSecond; };
struct sub_00000001404C3BF0_Entry { char gap[0x18]; unsigned short nValue; };
struct sub_00000001404C3BF0_Result { sub_00000001404C3BF0_Entry* pEntry; void* pNode; void* gap[2]; };
struct sub_00000001404C3BF0_Table { char gap[0x20]; sub_00000001404C3BF0_Result Find(sub_00000001404C3BF0_Key key); // 0x00000001404C4480
};
extern bool g_0000000141EDB11E; // 0x0000000141EDB11E
extern sub_00000001404C3BF0_Table g_00000001419F95B0; // 0x00000001419F95B0
extern sub_00000001404C3BF0_Table g_00000001419F95D0; // 0x00000001419F95D0
extern unsigned short g_000000014198E774; // 0x000000014198E774
struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}
void sub_000000014025BE40(unsigned char version,const char* text,void* out,int row); // 0x000000014025BE40
void sub_000000014025BD40(unsigned char version,const char* text,void* out,int row); // 0x000000014025BD40
// iblis: differs source-known schema callback physical signature; implementation remains opaque.

// Actual modern row-template lifetime from supported unpaired1402FB1D0, inlined here.
__forceinline D2TxtRowVector LoadRows(unsigned char version,D2BinFieldStrc* fields){
 D2TxtRowVector rows;
 D2TxtRowCallback callback;
 callback.nTaggedObject=1;
 // non-original: explicit proven fixed-size inline allocation path of the actual callback.
 void** functor=callback.aInlineData;
 functor[1]=&rows; functor[0]=gpRowFunctorVTable;
 DATATBLS_CompileTxt(version,"gems","gems","gems",fields,0xC0,&callback);
 return static_cast<D2TxtRowVector&&>(rows);
}


// 0x00000001402609E0
void DATATBLS_LoadGemsTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] = {
      { "name", 1,31,0,nullptr },
      { "letter",1,5,32,nullptr },
      { "code",11,0,40,&pDataTables->linker },
      { "transform",4,0,47,nullptr },
      { "weaponmod1code",28,0,48,reinterpret_cast<void*>(sub_000000014025BE40) },
      { "weaponmod1param",28,0,52,reinterpret_cast<void*>(sub_000000014025BD40) },
      { "weaponmod1min",2,0,56,nullptr },
      { "weaponmod1max",2,0,60,nullptr },
      { "weaponmod2code",28,0,64,reinterpret_cast<void*>(sub_000000014025BE40) },
      { "weaponmod2param",28,0,68,reinterpret_cast<void*>(sub_000000014025BD40) },
      { "weaponmod2min",2,0,72,nullptr },
      { "weaponmod2max",2,0,76,nullptr },
      { "weaponmod3code",28,0,80,reinterpret_cast<void*>(sub_000000014025BE40) },
      { "weaponmod3param",28,0,84,reinterpret_cast<void*>(sub_000000014025BD40) },
      { "weaponmod3min",2,0,88,nullptr },
      { "weaponmod3max",2,0,92,nullptr },
      { "helmmod1code",28,0,96,reinterpret_cast<void*>(sub_000000014025BE40) },
      { "helmmod1param",28,0,100,reinterpret_cast<void*>(sub_000000014025BD40) },
      { "helmmod1min",2,0,104,nullptr },
      { "helmmod1max",2,0,108,nullptr },
      { "helmmod2code",28,0,112,reinterpret_cast<void*>(sub_000000014025BE40) },
      { "helmmod2param",28,0,116,reinterpret_cast<void*>(sub_000000014025BD40) },
      { "helmmod2min",2,0,120,nullptr },
      { "helmmod2max",2,0,124,nullptr },
      { "helmmod3code",28,0,128,reinterpret_cast<void*>(sub_000000014025BE40) },
      { "helmmod3param",28,0,132,reinterpret_cast<void*>(sub_000000014025BD40) },
      { "helmmod3min",2,0,136,nullptr },
      { "helmmod3max",2,0,140,nullptr },
      { "shieldmod1code",28,0,144,reinterpret_cast<void*>(sub_000000014025BE40) },
      { "shieldmod1param",28,0,148,reinterpret_cast<void*>(sub_000000014025BD40) },
      { "shieldmod1min",2,0,152,nullptr },
      { "shieldmod1max",2,0,156,nullptr },
      { "shieldmod2code",28,0,160,reinterpret_cast<void*>(sub_000000014025BE40) },
      { "shieldmod2param",28,0,164,reinterpret_cast<void*>(sub_000000014025BD40) },
      { "shieldmod2min",2,0,168,nullptr },
      { "shieldmod2max",2,0,172,nullptr },
      { "shieldmod3code",28,0,176,reinterpret_cast<void*>(sub_000000014025BE40) },
      { "shieldmod3param",28,0,180,reinterpret_cast<void*>(sub_000000014025BD40) },
      { "shieldmod3min",2,0,184,nullptr },
      { "shieldmod3max",2,0,188,nullptr },
      { "end",0,0,0,nullptr }
    };

    pDataTables->tTable=LoadRows(nDataSet,pTbl);

    Gem* first=static_cast<Gem*>(pDataTables->tTable.pData);
    Gem* last=first+pDataTables->tTable.nSize;
    // non-original: initialized fallback buffer avoids an indeterminate read for invalid item references.
    char reference[5]={};
    if(first!=last) {
      auto table=g_0000000141EDB11E ? &g_00000001419F95B0 : &g_00000001419F95D0;
      unsigned short fallback=g_000000014198E774;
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
        Size length=reference[0]?strlen(reference):0;
        auto result=table->Find({reference,reinterpret_cast<void*>(length)});
        gem->string=result.pEntry?result.pEntry->nValue:fallback;
      }
    }
    for(Size i=0;i<pDataTables->tTable.nSize;++i) {
      pDataTables->items[i].gem=-1;
      int id=static_cast<Gem*>(pDataTables->tTable.pData)[i].item;
      if(id>=0)pDataTables->items[id].gem=static_cast<int>(i);
    }

}
