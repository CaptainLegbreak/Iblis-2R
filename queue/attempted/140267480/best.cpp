// iblis: std:c++17
// Full ordinary Properties48 row MoveFrom. Complete primary ItemTbls1604/current
// Properties262DD0 factory establishes48B record and24B vector. Caller handles
// destination destruction; borrowed destination reuse is part of MoveFrom.
#include <vcruntime_new.h>
using Size=unsigned long long;
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Alloc(Size,Size);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Row{unsigned short code;unsigned char sets[7],reserved9;short values[7];unsigned char funcs[7],reserved1F;short stats[7],reserved2E;};
static_assert(sizeof(Row)==48,"actual current property field offsets0/2/A/18/20");
struct Array{Row*data;Size size,taggedCapacity;void MoveFrom(Array*);};
// 0x0000000140267480
void Array::MoveFrom(Array*source){
 if((long long)source->taggedCapacity>=0){taggedCapacity&=0x7FFFFFFFFFFFFFFFull;data=source->data;size=source->size;taggedCapacity=source->taggedCapacity&0x7FFFFFFFFFFFFFFFull;source->data=nullptr;source->size=0;source->taggedCapacity&=0x8000000000000000ull;}
 else{
  size=0;auto first=source->data;auto end=first+source->size;Size count=end-first;
  if(count>(taggedCapacity&0x7FFFFFFFFFFFFFFFull)||(long long)taggedCapacity>=0){auto a=sub_0000000140BB4BD0();data=static_cast<Row*>(a->Alloc(count*sizeof(Row),16));taggedCapacity=count&0x7FFFFFFFFFFFFFFFull;}
  auto target=data;while(first!=end){new(target)Row(*first);++target;++first;}size=count;
 }
}
