// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
#include <new>
struct Record {unsigned words[4];};
struct Array {Record* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;Array(const Array& source);};
// 0x000000014041ECA0
Array::Array(const Array& source):data(nullptr),size(0),capacity(0),notOwned(0){const Record* first=source.data;const Record* end=first+source.size;auto count=end-first;auto alloc=sub_0000000140BB4BD0();data=static_cast<Record*>(alloc->pVtbl->Alloc(alloc,count*16,16));capacity=count;notOwned=0;auto output=data;for(auto p=first;p!=end;++p,++output)new(output)Record(*p);size=count;}
