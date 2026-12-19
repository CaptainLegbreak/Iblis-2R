// iblis: std:c++17
// Source-positive TCExInfo vector resize: primary MonsterTbls1440 plus complete
// current ParseItem2B2A20 calls info-vector+38,size+1. Pure allocator/copy dependencies.
using Size=unsigned long long;
using Diff=long long;
extern "C" void*memcpy(void*,const void*,Size);
extern "C" void*memset(void*,int,Size);
#include <vcruntime_new.h>
struct IAllocator_415AEB00;
struct VTable{void*zero;void*(*Alloc)(IAllocator_415AEB00*,Size,Size);void*other[2];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Alloc(Size,Size);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Info{int classic,probability;unsigned short itemId,txtRow,flags;short quality[6];short reserved;
 // iblis: differs labelled member-init/body boundary: trailing reserved word initialized before scalar and quality-array defaults.
 __forceinline Info():reserved(0){classic=0;probability=0;itemId=0xFFFF;txtRow=0;flags=0;memset(quality,0,sizeof(quality));}
};
static_assert(sizeof(Info)==28,"full primary Info28 extent");
struct Array{Info*data;Size size;Size capacity:63;Size notOwned:1;
 __forceinline void Erase(Info*first,Info*last){auto end=data+size;if(first!=last){Diff count=end-last;memcpy(first,last,count*sizeof(Info));size=(first+count)-data;}}
 __forceinline void Reserve(Size want){if(want>capacity){Size next=capacity+capacity/2;if(next<want)next=want;capacity=next;auto allocator=sub_0000000140BB4BD0();auto memory=static_cast<Info*>(allocator->Alloc(next*sizeof(Info),16));auto source=data;auto end=source+size;auto target=memory;while(source!=end){new(target)Info(*source);++source;++target;}if(!notOwned){auto old=data;auto a=sub_0000000140BB4BD0();a->Free(old);}notOwned=0;data=memory;}}
 void Resize(Size);
};
// 0x00000001402BD400
void Array::Resize(Size next){if(next<size){Erase(data+next,data+size);}else if(next>size){Reserve(next);auto first=data+size;auto end=data+next;while(first!=end){new(first)Info;++first;}size=next;}}






