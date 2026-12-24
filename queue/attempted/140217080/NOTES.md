
## 2r-lanes0709-esk (esk), 2026-12-19 05:50:25

Full source-led Sets/SetItems attempt; no EQUAL claimed.

Identity: complete permitted Codex ItemTbls_00634DC0.cpp schemas and item-to-set association, plus current complete known gameplay parent. Modern Sets parses300B records then expands each into352B runtime records with six zero-initialized pointers at0x130; SetItems460B. UIclass, disabled/spawnable/Chronicle/ladder/DropConditionCalc/diablocloneweight fields individually corroborated. DropConditionCalc2C2240 remains ADDRESS ONLY: independent Items2595B0 binds same callback/type28 and matched448B resize constructor initializes its expression-index field to-1; standard UsageConditionCalc2C1CF0 is distinct. No callback body or callable ABI reconstructed.

Actual source framework: plain32B Field, typed40B callback, real GetTables assert boundary, physical allocator, actual32B lookup Result and16B key constructor. THREE retail assert macros preserved. Complete classic source comments about x86 string-count/dummy-name steering deliberately omitted.

Compile sequence: first9112raw/9091norm used incorrect unsigned division in explicit byte-alias index; REJECT that index arithmetic. Signed delta/352 gives9128raw/9107norm. Ending second vector lifecycle before association shrinks frame1798 to1758 but leaves code length9107; native1748, so many stack/scalar-allocation phases remain. Outer-data snapshot inert. One shell quoting error repeated previous source; two header probes failed because pinned match header search cannot find crtdbg.h even with process INCLUDE, no settings/tool/header bypass attempted. Standard real placement-new primitive declared locally instead. Correct placement copy construction starts element lifetime and gives9143raw/9122norm. This final portable source is preferred to earlier raw-assignment drafts; many operand/loop/home differences remain, NOT an isolated13B fix. No padding/qualifiers/flags/clobber tricks. No byte/disassembly/object artifacts committed.

Aliases use labelled Win64 byte-address difference so unrelated pointers are not subtracted as C++ pointers; signed division is deliberate. Current signature names/consistency not claimed checked because no EQUAL. Source-only complete valid baseline follows so automatic best metric cannot hide it.

`cpp
#include "D2Assert.h"
using Size = unsigned long long;
// Standard placement-new primitive; pinned header search currently omits SDK crtdbg.h.
inline void* operator new(Size,void* p) noexcept{return p;}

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

// Actual plain32B schema from supported93847 source, no qualifiers or packed kind model.
struct D2BinFieldStrc {const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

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

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpSetsVTable[]; // 0x000000014163BDF0
extern void* gpSetItemsVTable[]; // 0x000000014163BFA0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,D2TxtRowCallback*); // 0x0000000140203F60
void MoveSets(D2TxtRowVector*,D2TxtRowVector*); // 0x000000014021FD30
void MoveSetItems(D2TxtRowVector*,D2TxtRowVector*); // 0x000000014021FA70
void ReserveSets(D2TxtRowVector*,Size); // 0x00000001402218F0
void* CreateLinker(); // 0x0000000140761F90
int AddLinkRecord(void*,const char*,int=0); // 0x00000001407623F0
void PropertyParser(unsigned char,const char*,void*,int); // 0x0000000140214F40
void ParamParser(unsigned char,const char*,void*,int); // 0x0000000140214E40
unsigned short ParseString(const char*); // 0x00000001401F88B0
// Address-only symbol. Two independently source-identified Items/Sets parents bind this
// modern DropConditionCalc expression-index callback; no body or callable ABI asserted.
extern char DropConditionParser; // 0x000000014028DA80
struct ParsedSet {unsigned short id,stringId,version,pad6;int unknown8,count; char data10[0x12C-0x10];};
struct SetItem {unsigned short id;char name[32];unsigned short version,stringId;char pad26[0x30-0x26];short setId,index;char data34[0x1CC-0x34];};
struct Set {ParsedSet prefix; SetItem*items[6];
 __forceinline Set(const ParsedSet&r):prefix(r),items{}{}
};
static_assert(sizeof(ParsedSet)==300,"parsed extent");static_assert(sizeof(Set)==352,"runtime extent");static_assert(sizeof(SetItem)==460,"item extent");
struct D2DataTables {char prefix[0x18];void*uiClass;char toSounds[0x530-0x20];void*sounds;char toColors[0xDA0-0x538];void*colors;char toSets[0x13A0-0xDA8];void*setsLinker;D2TxtRowVector sets;void*setItemsLinker;D2TxtRowVector items;};
struct D2DataTablesSlotStrc {D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline unsigned long long Length_1401F88B0(const char*);
struct sub_0000000140477D10_Key
{
    // Supported StringView construction boundary over the same16B data/length words; pointer-sized length physicalview labelled non-original.
    sub_0000000140477D10_Key(const char* text){pFirst=(void*)text;pSecond=(void*)Length_1401F88B0(text);}
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};

struct sub_0000000140477D10_Entry
{
    char aUnk00[0x18];
    unsigned short nValue;   // 0x18
};

struct sub_0000000140477D10_Result
{
    sub_0000000140477D10_Entry* pEntry;   // 0x00
    void* pNode;                          // 0x08
    void* aUnk10[2];                      // 0x10
};

struct sub_0000000140477D10_Table
{
    char aUnk00[0x20];
    sub_0000000140477D10_Result Find(const sub_0000000140477D10_Key& tKey);   // 0x0000000140478500
    // iblis: differs non-original read-only lookup key reference view: Win64 both16B by-value and const-reference pass the same R8 pointer; key is local and unused after Find. No callee body or immutable-memory/clobber claim.
};

extern bool g_0000000141DEBF76;   // 0x0000000141DEBF76
extern sub_0000000140477D10_Table g_000000014190A3C0;   // 0x000000014190A3C0
extern sub_0000000140477D10_Table g_000000014190A3E0;   // 0x000000014190A3E0
extern "C" unsigned long long strlen(const char*);
// Actual supported93847 StringLength helper shape from completeRunes/CharStats source: zero only in the empty arm, standardstrlen otherwise.
inline unsigned long long Length_1401F88B0(const char* text){unsigned long long n;if(*text)n=strlen(text);else n=0;return n;}

// Full primary ItemTbls_00634DC0.cpp schemas and association loop, with individually
// corroborated modern columns and vector lifecycle. Parsed payload's unknown fields
// are retained as ordinary DATA; no generated executable bytes or unknown callback bodies.
// 0x0000000140217080
void DATATBLS_LoadSets_SetItemsTxt(unsigned char version){
 auto tables=GetTables(version);
 D2BinFieldStrc setsFields[]={
        {"index",17,0,0x0,&tables->setsLinker},
        {"name",24,0,0x2,reinterpret_cast<void*>(ParseString)},
        {"version",3,0,0x4,nullptr},
        {"pcode2a",28,0,0x14,reinterpret_cast<void*>(PropertyParser)},
        {"pparam2a",28,0,0x18,reinterpret_cast<void*>(ParamParser)},
        {"pmin2a",2,0,0x1C,nullptr},
        {"pmax2a",2,0,0x20,nullptr},
        {"pcode2b",28,0,0x24,reinterpret_cast<void*>(PropertyParser)},
        {"pparam2b",28,0,0x28,reinterpret_cast<void*>(ParamParser)},
        {"pmin2b",2,0,0x2C,nullptr},
        {"pmax2b",2,0,0x30,nullptr},
        {"pcode3a",28,0,0x34,reinterpret_cast<void*>(PropertyParser)},
        {"pparam3a",28,0,0x38,reinterpret_cast<void*>(ParamParser)},
        {"pmin3a",2,0,0x3C,nullptr},
        {"pmax3a",2,0,0x40,nullptr},
        {"pcode3b",28,0,0x44,reinterpret_cast<void*>(PropertyParser)},
        {"pparam3b",28,0,0x48,reinterpret_cast<void*>(ParamParser)},
        {"pmin3b",2,0,0x4C,nullptr},
        {"pmax3b",2,0,0x50,nullptr},
        {"pcode4a",28,0,0x54,reinterpret_cast<void*>(PropertyParser)},
        {"pparam4a",28,0,0x58,reinterpret_cast<void*>(ParamParser)},
        {"pmin4a",2,0,0x5C,nullptr},
        {"pmax4a",2,0,0x60,nullptr},
        {"pcode4b",28,0,0x64,reinterpret_cast<void*>(PropertyParser)},
        {"pparam4b",28,0,0x68,reinterpret_cast<void*>(ParamParser)},
        {"pmin4b",2,0,0x6C,nullptr},
        {"pmax4b",2,0,0x70,nullptr},
        {"pcode5a",28,0,0x74,reinterpret_cast<void*>(PropertyParser)},
        {"pparam5a",28,0,0x78,reinterpret_cast<void*>(ParamParser)},
        {"pmin5a",2,0,0x7C,nullptr},
        {"pmax5a",2,0,0x80,nullptr},
        {"pcode5b",28,0,0x84,reinterpret_cast<void*>(PropertyParser)},
        {"pparam5b",28,0,0x88,reinterpret_cast<void*>(ParamParser)},
        {"pmin5b",2,0,0x8C,nullptr},
        {"pmax5b",2,0,0x90,nullptr},
        {"fcode1",28,0,0x94,reinterpret_cast<void*>(PropertyParser)},
        {"fparam1",28,0,0x98,reinterpret_cast<void*>(ParamParser)},
        {"fmin1",2,0,0x9C,nullptr},
        {"fmax1",2,0,0xA0,nullptr},
        {"fcode2",28,0,0xA4,reinterpret_cast<void*>(PropertyParser)},
        {"fparam2",28,0,0xA8,reinterpret_cast<void*>(ParamParser)},
        {"fmin2",2,0,0xAC,nullptr},
        {"fmax2",2,0,0xB0,nullptr},
        {"fcode3",28,0,0xB4,reinterpret_cast<void*>(PropertyParser)},
        {"fparam3",28,0,0xB8,reinterpret_cast<void*>(ParamParser)},
        {"fmin3",2,0,0xBC,nullptr},
        {"fmax3",2,0,0xC0,nullptr},
        {"fcode4",28,0,0xC4,reinterpret_cast<void*>(PropertyParser)},
        {"fparam4",28,0,0xC8,reinterpret_cast<void*>(ParamParser)},
        {"fmin4",2,0,0xCC,nullptr},
        {"fmax4",2,0,0xD0,nullptr},
        {"fcode5",28,0,0xD4,reinterpret_cast<void*>(PropertyParser)},
        {"fparam5",28,0,0xD8,reinterpret_cast<void*>(ParamParser)},
        {"fmin5",2,0,0xDC,nullptr},
        {"fmax5",2,0,0xE0,nullptr},
        {"fcode6",28,0,0xE4,reinterpret_cast<void*>(PropertyParser)},
        {"fparam6",28,0,0xE8,reinterpret_cast<void*>(ParamParser)},
        {"fmin6",2,0,0xEC,nullptr},
        {"fmax6",2,0,0xF0,nullptr},
        {"fcode7",28,0,0xF4,reinterpret_cast<void*>(PropertyParser)},
        {"fparam7",28,0,0xF8,reinterpret_cast<void*>(ParamParser)},
        {"fmin7",2,0,0xFC,nullptr},
        {"fmax7",2,0,0x100,nullptr},
        {"fcode8",28,0,0x104,reinterpret_cast<void*>(PropertyParser)},
        {"fparam8",28,0,0x108,reinterpret_cast<void*>(ParamParser)},
        {"fmin8",2,0,0x10C,nullptr},
        {"fmax8",2,0,0x110,nullptr},
        {"uiclass",13,0,0x10,&tables->uiClass},
        {"end",0,0,0x0,nullptr},
 };
 tables->setsLinker=CreateLinker();
 {
 D2TxtRowVector rows; D2TxtRowCallback callback(gpSetsVTable,&rows);
 DATATBLS_CompileTxt(version,"Sets","Sets","Sets",setsFields,sizeof(ParsedSet),&callback);
 D2TxtRowVector result;ReserveSets(&result,rows.nSize);
 auto first=(ParsedSet*)rows.pData;auto last=first+rows.nSize;
 auto data=(Set*)result.pData;
 for(;first!=last;++first){
  Set value(*first);
  // Non-original explicit Win64 byte-address alias index implements ordinary
  // alias-safe vector append without subtracting unrelated C++ pointers.
  auto index=static_cast<Size>((reinterpret_cast<long long>(&value)-reinterpret_cast<long long>(data))/static_cast<long long>(sizeof(Set)));
  if(result.nSize==(static_cast<Size>(result.nCapacity)&0x7FFFFFFFFFFFFFFFULL)){ReserveSets(&result,(static_cast<Size>(result.nCapacity)&0x7FFFFFFFFFFFFFFFULL)+1);data=(Set*)result.pData;}
  if(index<result.nSize)new(data+result.nSize)Set(data[index]);else new(data+result.nSize)Set(value);
  ++result.nSize;
 }
 if(!(rows.nCapacity&0x8000000000000000ULL)){auto memory=rows.pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);rows.pData=nullptr;}
 auto target=&tables->sets;if(target!=&result){if(target->nCapacity>=0){auto memory=target->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);target->pData=nullptr;}MoveSets(target,&result);}
 if(!(result.nCapacity&0x8000000000000000ULL)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
 D2_ASSERT(tables->sets.nSize<32767);
 D2BinFieldStrc itemsFields[]={
        {"index",1,31,0x2,nullptr},
        {"item",9,0,0x28,nullptr},
        {"set",22,0,0x30,&tables->setsLinker},
        {"disabled",29,2,0x2C,nullptr},
        {"spawnable",29,0,0x2C,nullptr},
        {"disableChronicle",29,3,0x2C,nullptr},
        {"firstLadderSeason",3,0,0x8A,nullptr},
        {"lastLadderSeason",3,0,0x8C,nullptr},
        {"DropConditionCalc",28,0,0x90,reinterpret_cast<void*>(&DropConditionParser)},
        {"lvl",3,0,0x34,nullptr},
        {"lvl req",3,0,0x36,nullptr},
        {"rarity",2,0,0x38,nullptr},
        {"cost mult",2,0,0x3C,nullptr},
        {"cost add",2,0,0x40,nullptr},
        {"chrtransform",13,0,0x44,&tables->colors},
        {"invtransform",13,0,0x45,&tables->colors},
        {"flippyfile",1,31,0x46,nullptr},
        {"invfile",1,31,0x66,nullptr},
        {"dropsound",22,0,0x86,&tables->sounds},
        {"dropsfxframe",4,0,0x94,nullptr},
        {"usesound",22,0,0x88,&tables->sounds},
        {"add func",4,0,0x95,nullptr},
        {"prop1",28,0,0x98,reinterpret_cast<void*>(PropertyParser)},
        {"par1",28,0,0x9C,reinterpret_cast<void*>(ParamParser)},
        {"min1",2,0,0xA0,nullptr},
        {"max1",2,0,0xA4,nullptr},
        {"prop2",28,0,0xA8,reinterpret_cast<void*>(PropertyParser)},
        {"par2",28,0,0xAC,reinterpret_cast<void*>(ParamParser)},
        {"min2",2,0,0xB0,nullptr},
        {"max2",2,0,0xB4,nullptr},
        {"prop3",28,0,0xB8,reinterpret_cast<void*>(PropertyParser)},
        {"par3",28,0,0xBC,reinterpret_cast<void*>(ParamParser)},
        {"min3",2,0,0xC0,nullptr},
        {"max3",2,0,0xC4,nullptr},
        {"prop4",28,0,0xC8,reinterpret_cast<void*>(PropertyParser)},
        {"par4",28,0,0xCC,reinterpret_cast<void*>(ParamParser)},
        {"min4",2,0,0xD0,nullptr},
        {"max4",2,0,0xD4,nullptr},
        {"prop5",28,0,0xD8,reinterpret_cast<void*>(PropertyParser)},
        {"par5",28,0,0xDC,reinterpret_cast<void*>(ParamParser)},
        {"min5",2,0,0xE0,nullptr},
        {"max5",2,0,0xE4,nullptr},
        {"prop6",28,0,0xE8,reinterpret_cast<void*>(PropertyParser)},
        {"par6",28,0,0xEC,reinterpret_cast<void*>(ParamParser)},
        {"min6",2,0,0xF0,nullptr},
        {"max6",2,0,0xF4,nullptr},
        {"prop7",28,0,0xF8,reinterpret_cast<void*>(PropertyParser)},
        {"par7",28,0,0xFC,reinterpret_cast<void*>(ParamParser)},
        {"min7",2,0,0x100,nullptr},
        {"max7",2,0,0x104,nullptr},
        {"prop8",28,0,0x108,reinterpret_cast<void*>(PropertyParser)},
        {"par8",28,0,0x10C,reinterpret_cast<void*>(ParamParser)},
        {"min8",2,0,0x110,nullptr},
        {"max8",2,0,0x114,nullptr},
        {"prop9",28,0,0x118,reinterpret_cast<void*>(PropertyParser)},
        {"par9",28,0,0x11C,reinterpret_cast<void*>(ParamParser)},
        {"min9",2,0,0x120,nullptr},
        {"max9",2,0,0x124,nullptr},
        {"aprop1a",28,0,0x128,reinterpret_cast<void*>(PropertyParser)},
        {"apar1a",28,0,0x12C,reinterpret_cast<void*>(ParamParser)},
        {"amin1a",2,0,0x130,nullptr},
        {"amax1a",2,0,0x134,nullptr},
        {"aprop1b",28,0,0x138,reinterpret_cast<void*>(PropertyParser)},
        {"apar1b",28,0,0x13C,reinterpret_cast<void*>(ParamParser)},
        {"amin1b",2,0,0x140,nullptr},
        {"amax1b",2,0,0x144,nullptr},
        {"aprop2a",28,0,0x148,reinterpret_cast<void*>(PropertyParser)},
        {"apar2a",28,0,0x14C,reinterpret_cast<void*>(ParamParser)},
        {"amin2a",2,0,0x150,nullptr},
        {"amax2a",2,0,0x154,nullptr},
        {"aprop2b",28,0,0x158,reinterpret_cast<void*>(PropertyParser)},
        {"apar2b",28,0,0x15C,reinterpret_cast<void*>(ParamParser)},
        {"amin2b",2,0,0x160,nullptr},
        {"amax2b",2,0,0x164,nullptr},
        {"aprop3a",28,0,0x168,reinterpret_cast<void*>(PropertyParser)},
        {"apar3a",28,0,0x16C,reinterpret_cast<void*>(ParamParser)},
        {"amin3a",2,0,0x170,nullptr},
        {"amax3a",2,0,0x174,nullptr},
        {"aprop3b",28,0,0x178,reinterpret_cast<void*>(PropertyParser)},
        {"apar3b",28,0,0x17C,reinterpret_cast<void*>(ParamParser)},
        {"amin3b",2,0,0x180,nullptr},
        {"amax3b",2,0,0x184,nullptr},
        {"aprop4a",28,0,0x188,reinterpret_cast<void*>(PropertyParser)},
        {"apar4a",28,0,0x18C,reinterpret_cast<void*>(ParamParser)},
        {"amin4a",2,0,0x190,nullptr},
        {"amax4a",2,0,0x194,nullptr},
        {"aprop4b",28,0,0x198,reinterpret_cast<void*>(PropertyParser)},
        {"apar4b",28,0,0x19C,reinterpret_cast<void*>(ParamParser)},
        {"amin4b",2,0,0x1A0,nullptr},
        {"amax4b",2,0,0x1A4,nullptr},
        {"aprop5a",28,0,0x1A8,reinterpret_cast<void*>(PropertyParser)},
        {"apar5a",28,0,0x1AC,reinterpret_cast<void*>(ParamParser)},
        {"amin5a",2,0,0x1B0,nullptr},
        {"amax5a",2,0,0x1B4,nullptr},
        {"aprop5b",28,0,0x1B8,reinterpret_cast<void*>(PropertyParser)},
        {"apar5b",28,0,0x1BC,reinterpret_cast<void*>(ParamParser)},
        {"amin5b",2,0,0x1C0,nullptr},
        {"amax5b",2,0,0x1C4,nullptr},
        {"diablocloneweight",2,0,0x1C8,nullptr},
        {"end",0,0,0x0,nullptr},
 };
 tables->setItemsLinker=CreateLinker();
 D2TxtRowVector* target;
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpSetItemsVTable,&rows);
 DATATBLS_CompileTxt(version,"SetItems","SetItems","SetItems",itemsFields,sizeof(SetItem),&callback);
 D2TxtRowVector result;MoveSetItems(&result,&rows);
 if(!(rows.nCapacity&0x8000000000000000ULL)){auto memory=rows.pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);rows.pData=nullptr;}
 target=&tables->items;if(target!=&result){if(target->nCapacity>=0){auto memory=target->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);target->pData=nullptr;}MoveSetItems(target,&result);}
 if(!(result.nCapacity&0x8000000000000000ULL)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
 D2_ASSERT(tables->items.nSize<32767);
 for(Size i=0;i<tables->items.nSize;++i){
  auto item=&((SetItem*)target->pData)[i];item->id=static_cast<unsigned short>(i);
  AddLinkRecord(tables->setItemsLinker,item->name);
  sub_0000000140477D10_Key key(item->name);
  auto table=g_0000000141DEBF76?&g_000000014190A3C0:&g_000000014190A3E0;
  auto found=table->Find(key);item->stringId=found.pEntry?found.pEntry->nValue:5383;
  if(item->setId>=0&&static_cast<Size>(item->setId)<tables->sets.nSize){
   auto set=&((Set*)tables->sets.pData)[item->setId];
   if(set->prefix.count<6){item->version=set->prefix.version;item->index=static_cast<short>(set->prefix.count);set->items[item->index]=item;++set->prefix.count;}
  }
 }
}

`
