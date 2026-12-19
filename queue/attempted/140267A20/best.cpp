// iblis: std:c++17
// Ordinary gem192B row-vector MoveFrom, established by full LoadGems primary1115
// and current CompileTxt/MoveFrom publication callers. Destination lifecycle is handled
// by caller; borrowed destination may be reused on borrowed source path.
#include <vcruntime_new.h>
using Size=unsigned long long;
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Alloc(Size,Size);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Mod{int code,param,min,max;};
struct Row{char name[32],letter[6];short reserved;int item;unsigned short stringId;unsigned char nummods,transform;Mod mods[3][3];};
static_assert(sizeof(Row)==192,"full primary gem parsed row extent");
struct Array{Row*data;Size size;Size taggedCapacity;__forceinline void CopyRange(Row*first,Row*end,Size count){  if(count>(taggedCapacity&0x7FFFFFFFFFFFFFFFull)||(long long)taggedCapacity>=0){auto a=sub_0000000140BB4BD0();data=static_cast<Row*>(a->Alloc(count*sizeof(Row),16));taggedCapacity=count&0x7FFFFFFFFFFFFFFFull;}
  auto target=data;while(first!=end){new(target)Row(*first);++target;++first;}size=count;}void MoveFrom(Array*);};
// 0x0000000140267A20
void Array::MoveFrom(Array*source){
 if((long long)source->taggedCapacity>=0){taggedCapacity&=0x7FFFFFFFFFFFFFFFull;data=source->data;size=source->size;taggedCapacity=source->taggedCapacity&0x7FFFFFFFFFFFFFFFull;source->data=nullptr;source->size=0;source->taggedCapacity&=0x8000000000000000ull;}
 else{
  size=0;auto first=source->data;auto end=first+source->size;Size count=end-first;
  CopyRange(first,end,count);
 }
}


