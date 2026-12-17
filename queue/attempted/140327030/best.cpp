// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
#include <new>
struct Element {void* first;void* second;Element(Element&& source):first(source.first),second(source.second){source.first=nullptr;source.second=nullptr;}};
struct Array {Element* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1; Array(Array&& source);};
// 0x0000000140327030
Array::Array(Array&& sourceValue):data(nullptr),size(0),capacity(0),notOwned(0) {
 auto self=this;auto source=&sourceValue;
 auto first=source->data;
 if(!source->notOwned) {
  self->data=first;self->size=source->size;self->capacity=source->capacity;
  source->capacity=0;source->data=nullptr;source->size=0;
 } else {
  auto end=first+source->size;
  auto count=end-first;
  auto a=sub_0000000140BB4BD0();
  auto output=static_cast<Element*>(a->pVtbl->Alloc(a,count*16,16));
  self->data=output;self->capacity=count;self->notOwned=0;
  for(auto p=first;p!=end;++p)new(output++)Element(static_cast<Element&&>(*p));
  self->size=count;
 }
}
