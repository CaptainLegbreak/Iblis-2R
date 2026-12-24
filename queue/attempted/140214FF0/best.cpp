#include "D2Assert.h"
// Complete primary ItemTbls.cpp739 MagicSuffix/Prefix/Automagic loader; modern140B row removes divide.
// Supported actual32B fields,40B inline row callback,24B nontrivial returning vector.
using Size=unsigned long long;
extern "C" void*memcpy(void*,const void*,Size);
#pragma intrinsic(memcpy)
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct IAllocator_415AEB00;struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct RowStorage{void*data;Size size;long long capacity;};struct Rows;
void sub_0000000140221FD0(RowStorage*,RowStorage*); // 0x0000000140221FD0
// Ordinary concrete140B row-vector move constructor, source-known from all three returning loads.
struct Rows:RowStorage{__forceinline Rows(){data=nullptr;size=0;capacity=0;} __forceinline Rows(RowStorage*o){sub_0000000140221FD0(this,o);} __forceinline Rows(Rows&&o){sub_0000000140221FD0(this,&o);} __forceinline ~Rows(){if(capacity>=0){auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,data);}}};
struct Callback{struct Functor{void*vtable;RowStorage*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline Callback(void*v,RowStorage*r):object(){object.rows=r;object.vtable=v;}};
extern void*g_0000000141639BF0[]; // 0x0000000141639BF0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x0000000140203F60
// iblis: differs actual concrete schema/callback views, same seven physical inputs.
void sub_0000000140206B60(Rows*,Size); // 0x0000000140206B60
// iblis: differs same actual vector prefix of the matched140B record resize.
void PropertyParser(unsigned char,const char*,void*,int); // 0x0000000140214F40
void ParamParser(unsigned char,const char*,void*,int); // 0x0000000140214E40
// Address-only existing primary property/parameter formula parser roles; no callback ABI/body claim.
struct Record{char name[32];unsigned short stringId;char payload[106];};
static_assert(sizeof(Record)==140,"actual current affix extent");
struct Tables{char beforeClass[0x18];void*classes;char toColors[0xDA0-0x20];void*colors;char toTypes[0x1360-0xDA8];void*itemTypes;char toAffixes[0x1608-0x1368];Rows affixes;Record*suffix,*prefix,*automagic;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual16B dataset slots with source-proven affix/linker fields.
// non-original: separate input and returned-value ownership views share the real24-byte RowStorage base; no cast aliases or artificial storage.
// The source template's internal buffer captures allocation before GetAllocator; the returned value's temporary reads after it.
struct InputRows:RowStorage{__forceinline InputRows(){data=nullptr;size=0;capacity=0;} __forceinline ~InputRows(){if(capacity>=0){auto memory=data;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);}}};
__forceinline Rows Load(unsigned char version,const char*name,D2BinFieldStrc*fields){InputRows rows;Callback callback(g_0000000141639BF0,&rows);DATATBLS_CompileTxt(version,name,name,name,fields,140,&callback);return Rows(&rows);}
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

extern unsigned short g_000000014189F6E4; // 0x000000014189F6E4
// 0x0000000140214FF0
void sub_0000000140214FF0(unsigned char version){
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
  {"name",1,31,0,nullptr},
  {"spawnable",4,0,84,nullptr},
  {"level",2,0,88,nullptr},
  {"group",2,0,92,nullptr},
  {"version",3,0,34,nullptr},
  {"multiply",2,0,132,nullptr},
  {"add",2,0,136,nullptr},
  {"rare",4,0,100,nullptr},
  {"maxlevel",2,0,96,nullptr},
  {"levelreq",4,0,101,nullptr},
  {"classspecific",13,0,102,&table->classes},
  {"class",13,0,103,&table->classes},
  {"classlevelreq",4,0,104,nullptr},
  {"itype1",15,0,106,&table->itemTypes},
  {"itype2",15,0,108,&table->itemTypes},
  {"itype3",15,0,110,&table->itemTypes},
  {"itype4",15,0,112,&table->itemTypes},
  {"itype5",15,0,114,&table->itemTypes},
  {"itype6",15,0,116,&table->itemTypes},
  {"itype7",15,0,118,&table->itemTypes},
  {"etype1",15,0,120,&table->itemTypes},
  {"etype2",15,0,122,&table->itemTypes},
  {"etype3",15,0,124,&table->itemTypes},
  {"etype4",15,0,126,&table->itemTypes},
  {"etype5",15,0,128,&table->itemTypes},
  {"transformcolor",13,0,86,&table->colors},
  {"frequency",4,0,130,nullptr},
  {"mod1code",28,0,36,reinterpret_cast<void*>(PropertyParser)},
  {"mod1param",28,0,40,reinterpret_cast<void*>(ParamParser)},
  {"mod1min",2,0,44,nullptr},
  {"mod1max",2,0,48,nullptr},
  {"mod2code",28,0,52,reinterpret_cast<void*>(PropertyParser)},
  {"mod2param",28,0,56,reinterpret_cast<void*>(ParamParser)},
  {"mod2min",2,0,60,nullptr},
  {"mod2max",2,0,64,nullptr},
  {"mod3code",28,0,68,reinterpret_cast<void*>(PropertyParser)},
  {"mod3param",28,0,72,reinterpret_cast<void*>(ParamParser)},
  {"mod3min",2,0,76,nullptr},
  {"mod3max",2,0,80,nullptr},
  {"end",0,0,0,nullptr},
 };
 {
 Rows suffix=Load(version,"MagicSuffix",fields);
 Rows prefix=Load(version,"MagicPrefix",fields);
 Rows automagic=Load(version,"automagic",fields);
 sub_0000000140206B60(&table->affixes,suffix.size+prefix.size+automagic.size);
 table->suffix=static_cast<Record*>(table->affixes.data);
 memcpy(table->suffix,suffix.data,suffix.size*sizeof(Record));
 table->prefix=table->suffix+suffix.size;
 memcpy(table->prefix,prefix.data,prefix.size*sizeof(Record));
 table->automagic=table->prefix+prefix.size;
 memcpy(table->automagic,automagic.data,automagic.size*sizeof(Record));
 }
 auto first=static_cast<Record*>(table->affixes.data),last=first+table->affixes.size;
 if(first!=last){
 auto names=g_0000000141DEBF76?&g_000000014190A3C0:&g_000000014190A3E0;
 auto fallback=g_000000014189F6E4;
 for(;first!=last;++first){sub_0000000140477D10_Key key(first->name);auto found=names->Find(key);first->stringId=found.pEntry?found.pEntry->nValue:fallback;}
 }
}
