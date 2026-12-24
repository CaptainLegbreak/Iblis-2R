// iblis: std:c++17
// Resize of a growable array of 12-byte entries (a float pair and an int).
using Size=unsigned long long;
using Diff=long long;
extern "C" void*memcpy(void*,const void*,Size);
extern "C" void*memset(void*,int,Size);
#include <vcruntime_new.h>
struct IAllocator_415AEB00;
struct VTable_140275210{void*zero;void*(*Alloc)(IAllocator_415AEB00*,Size,Size);void*other[2];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Alloc(Size,Size);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Pair_140275210 { float x, y; };
struct Info_140275210 { Pair_140275210 xy; int n; };
static_assert(sizeof(Info_140275210)==12,"12-byte entry");
struct Array_140275210{Info_140275210*data;Size size;Size capacity:63;Size notOwned:1;
 __forceinline void Erase(Info_140275210*first,Info_140275210*last){auto end=data+size;if(first!=last){Diff count=end-last;memcpy(first,last,count*sizeof(Info_140275210));size=(first+count)-data;}}
 __forceinline void Reserve(Size want){if(want>capacity){Size next=capacity+capacity/2;if(next<want)next=want;capacity=next;auto allocator=sub_0000000140B3AC60();auto memory=static_cast<Info_140275210*>(allocator->Alloc(next*sizeof(Info_140275210),16));auto target=memory;auto source=data;auto end=source+size;while(source!=end){new(target)Info_140275210(*source);++source;++target;}if(!notOwned){auto old=data;auto a=sub_0000000140B3AC60();a->Free(old);}notOwned=0;data=memory;}}
 void Resize(Size);
};
// 0x0000000140275210
void Array_140275210::Resize(Size next){if(next<size){Erase(data+next,data+size);}else if(next>size){Reserve(next);auto first=data+size;auto end=data+next;while(first!=end){new(first)Info_140275210();++first;}size=next;}}







