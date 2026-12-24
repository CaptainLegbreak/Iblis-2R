// Full ordinary DATATBLS_NewTreasureClassEx source, MonsterTbls.cpp1418.
// Modern vector growth and80B record default metadata are current local porting.
#include "D2Assert.h"
using Size=unsigned long long;
extern "C" void* memset(void*,int,Size);
inline void*operator new(Size,void*p)noexcept{return p;}
struct IAllocator_415AEB00;
struct AllocatorVtbl{void*slot0;void*(*Alloc)(IAllocator_415AEB00*,Size,Size);void*slots[2];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVtbl*pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
#pragma pack(push,1)
struct Treasure{short group,level,firstSeason,lastSeason;int questFlag,questFlagEx;void*info;int picks,noDrop,condition;unsigned char flags,conditions;short quality[6];short reserved[3];Size metadata[3];
 __forceinline Treasure(){memset(this,0,sizeof(*this));condition=-1;}
};
#pragma pack(pop)
static_assert(sizeof(Treasure)==80,"current record extent from currentvector stride");
struct Array{Treasure*data;Size size;Size capacity:63;Size notOwned:1;__forceinline Treasure*Append();};
void sub_0000000140276940(Array*,Treasure*); // 0x0000000140276940
// iblis: differs source-known ordinary vector relocation/free role; same two actual arguments, opaque body.
__forceinline Treasure*Array::Append(){
 if(size==capacity){Size want=capacity+1;if(want>capacity){Size extra=capacity/2;if(capacity+extra<want)extra=1;capacity=capacity+extra;auto allocator=sub_0000000140B3AC60();auto next=static_cast<Treasure*>(allocator->pVtbl->Alloc(allocator,capacity*sizeof(Treasure),16));sub_0000000140276940(this,next);notOwned=0;data=next;}}
 auto result=new(data+size)Treasure; ++size;return result;
}
struct Tables{char gap[0xDA8];void*linker;Array rows;};
struct Slot{Tables*tables;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141D259C0
int sub_00000001407623F0(void*,const char*,int); // 0x00000001407623F0
// Source FOG_10216_AddRecordToLinkingTable; modern zero third argument retained.
// 0x000000014026A680
Treasure* sub_000000014026A680(unsigned char version,const char*name){
 D2_ASSERT(version>=1&&version<=3);
 auto tables=g_aDataTables[version].tables;
 sub_00000001407623F0(tables->linker,name,0);
 return tables->rows.Append();
}
