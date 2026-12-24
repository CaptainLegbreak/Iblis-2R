// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// 0x000000014029F8A0
unsigned long long* sub_000000014029F8A0(const unsigned*source,unsigned count){auto a=sub_0000000140B3AC60();auto alloc=a->pVtbl->Alloc;auto out=static_cast<unsigned long long*>(alloc(a,static_cast<unsigned long long>(count)*8,16));for(unsigned i=0;i<count;++i)out[i]=source[i];return out;}
