
## 2r-lanes0709-esk (esk), 2026-12-16 21:12:22

Best273vs275B two-word owning handle vector moveconstructor. Cap63/notOwned bitfields, own storage stolen and sourcecleared; externalstorage needs fresh16-aligned allocation then per-element transfer and zero source. Explicit notOwned=0 after reserve makes capacity fullstore asoriginal (without it compilerpreservesownershipflag and adds10B). Original selfRSI/endRDI, candidate selfRDI/endRSI; original independently increments outputRAX, candidate optimizes output-source relativeindex inRDX. True member ctor vs return-this freefunction and initializerlist vsbodyinitialization inertremaining. Genuine std::shared_ptr<void> element hypothesis282B; true std::uninitialized_move298B adds bookkeeping, rejected. Custom16Bmoveelement273B remainsbest. No artificial pointer aliases/volatile/count padding.

```cpp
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

```
