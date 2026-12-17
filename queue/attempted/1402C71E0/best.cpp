#include <new>
// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Record {unsigned char bytes[64];};
struct Array {Record* data;unsigned long long size;long long tag;void sub_00000001402C71E0(Array&& source);};
// Destination storage is initialized and empty; an inline-owned source is copied, a heap-owned one is transferred.
// 0x00000001402C71E0
void Array::sub_00000001402C71E0(Array&& source){if(source.tag>=0){auto transfer=source.data;tag&=0x7fffffffffffffffull;data=transfer;size=source.size;tag=source.tag&0x7fffffffffffffffull;source.data=nullptr;source.size=0;source.tag&=static_cast<long long>(0x8000000000000000ull);}else{size=0;auto first=source.data,end=first+source.size;auto count=end-first;if(static_cast<unsigned long long>(count)>(static_cast<unsigned long long>(tag)&0x7fffffffffffffffull)||tag>=0){auto alloc=sub_0000000140BB4BD0();data=(Record*)alloc->pVtbl->Alloc(alloc,count*64,16);tag=count&0x7fffffffffffffffull;}auto output=data;for(auto p=first;p!=end;++p,++output)new(output)Record(*p);size=count;}}
