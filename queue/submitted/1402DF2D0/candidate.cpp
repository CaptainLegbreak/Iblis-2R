// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct GlobalArray{unsigned long long*data;unsigned long long size;union{long long raw;struct{unsigned long long capacity:63;unsigned long long notOwned:1;};};};
extern GlobalArray g_array; // 0x0000000141E15520
// iblis: differs Explicit contiguous global-array view covers the observed data/count/tag fields at its marked base, base+8 and base+16; prior void* declaration only describes its first word.
inline void Reserve(GlobalArray*ignored,unsigned long long required){if(required>g_array.capacity){auto capacity=(g_array.capacity>>1)+g_array.capacity;if(capacity<required)capacity=required;// Labelled explicit tagged-capacity update, equivalent to assigning the low63-bit field.
auto oldTag=static_cast<unsigned long long>(g_array.raw);g_array.raw=oldTag^((oldTag^capacity)&0x7fffffffffffffffull);auto a=sub_0000000140BB4BD0();auto alloc=a->pVtbl->Alloc;auto data=static_cast<unsigned long long*>(alloc(a,capacity*8,16));auto out=data;auto old=g_array.data;for(auto end=old+g_array.size;old!=end;++old,++out)*out=*old;if(g_array.raw>=0){old=g_array.data;auto freeAlloc=sub_0000000140BB4BD0();freeAlloc->pVtbl->Free(freeAlloc,old);}g_array.data=data;g_array.notOwned=0;}}

// 0x00000001402DF2D0
void sub_00000001402DF2D0(void*self,unsigned long long required){Reserve(static_cast<GlobalArray*>(self),required);}
