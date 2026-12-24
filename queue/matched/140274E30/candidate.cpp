// iblis: std:c++17
// Source-positive chest-row resize: actual MonsterTbls2763 and current InitChest
// pass the per-difficulty vector with24B three-pointer rows. Pure allocator/copy dependencies.
using Size=unsigned long long;
using Diff=long long;
extern "C" void*memcpy(void*,const void*,Size);
extern "C" void*memset(void*,int,Size);
#include <vcruntime_new.h>
struct IAllocator_415AEB00;
struct VTable{void*zero;void*(*Alloc)(IAllocator_415AEB00*,Size,Size);void*other[2];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Alloc(Size,Size);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Source-positive three-TC-pointer row from actual InitChest primary and current caller.
// Only the vector prefix is modelled; no inline-buffer capacity is inferred.
struct TC;
struct Info { TC* values[3]; __forceinline Info():values{} {} };
static_assert(sizeof(Info)==24,"three actual chest TC pointers");
struct Array{Info*data;Size size;Size capacity:63;Size notOwned:1;
 __forceinline void Erase(Info*first,Info*last){auto end=data+size;if(first!=last){Diff count=end-last;memcpy(first,last,count*sizeof(Info));size=(first+count)-data;}}
 __forceinline void Reserve(Size want){if(want>capacity){Size next=capacity+capacity/2;if(next<want)next=want;capacity=next;auto allocator=sub_0000000140B3AC60();auto memory=static_cast<Info*>(allocator->Alloc(next*sizeof(Info),16));auto target=memory;auto source=data;auto end=source+size;while(source!=end){new(target)Info(*source);++source;++target;}if(!notOwned){auto old=data;auto a=sub_0000000140B3AC60();a->Free(old);}notOwned=0;data=memory;}}
 void Resize(Size);
};
// 0x0000000140274E30
void Array::Resize(Size next){if(next<size){Erase(data+next,data+size);}else if(next>size){Reserve(next);auto first=data+size;auto end=data+next;while(first!=end){new(first)Info;++first;}size=next;}}







