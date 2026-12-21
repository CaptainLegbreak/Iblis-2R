// iblis: std:c++17
// Resize of a growable array of 12-byte entries (a float pair and an int).
using Size=unsigned long long;
using Diff=long long;
extern "C" void*memcpy(void*,const void*,Size);
extern "C" void*memset(void*,int,Size);
#include <vcruntime_new.h>
struct IAllocator_415AEB00;
struct VTable_1402BD220{void*zero;void*(*Alloc)(IAllocator_415AEB00*,Size,Size);void*other[2];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Alloc(Size,Size);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Pair_1402BD220 { float x, y; };
struct Info_1402BD220 { Pair_1402BD220 xy; int n; };
static_assert(sizeof(Info_1402BD220)==12,"12-byte entry");
struct Array_1402BD220{Info_1402BD220*data;Size size;Size capacity:63;Size notOwned:1;
 __forceinline void Erase(Info_1402BD220*first,Info_1402BD220*last){auto end=data+size;if(first!=last){Diff count=end-last;memcpy(first,last,count*sizeof(Info_1402BD220));size=(first+count)-data;}}
 __forceinline void Reserve(Size want){if(want>capacity){Size next=capacity+capacity/2;if(next<want)next=want;capacity=next;auto allocator=sub_0000000140BB4BD0();auto memory=static_cast<Info_1402BD220*>(allocator->Alloc(next*sizeof(Info_1402BD220),16));auto target=memory;auto source=data;auto end=source+size;while(source!=end){new(target)Info_1402BD220(*source);++source;++target;}if(!notOwned){auto old=data;auto a=sub_0000000140BB4BD0();a->Free(old);}notOwned=0;data=memory;}}
 void Resize(Size);
};
// 0x00000001402BD220
void Array_1402BD220::Resize(Size next){if(next<size){Erase(data+next,data+size);}else if(next>size){Reserve(next);auto first=data+size;auto end=data+next;while(first!=end){new(first)Info_1402BD220();++first;}size=next;}}







