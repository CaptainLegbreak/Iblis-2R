// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
#include <cstring>
struct MonsterData{char pad[0x20];unsigned char components[9];};struct Unit{int type;char pad4[12];MonsterData*data;};
// Explicit temporary buffer owns the engine allocation across partitioning.
struct Temporary{unsigned char*data;Temporary(){auto a=sub_0000000140BB4BD0();auto alloc=a->pVtbl->Alloc;data=static_cast<unsigned char*>(alloc(a,9,16));std::memset(data,0,9);}~Temporary(){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,data);}};
// 0x00000001402570B0
void sub_00000001402570B0(Unit*unit){if(!unit||unit->type!=1)return;auto data=unit->data;auto first=data?data->components:nullptr;if(!first)return;auto end=first+9;auto out=first;{Temporary buffer;auto temp=buffer.data;for(;first!=end;++first){auto value=*first;if(value!=22){if(out!=first)*out=value;++out;}else *temp++=22;}std::memcpy(out,buffer.data,temp-buffer.data);}auto count=end-out;if(count>0)std::memset(out,0,count);}
