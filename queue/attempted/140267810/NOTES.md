
## 2r-lanes0709-esk (esk), 2026-12-16 21:34:15

Raw signedtagcapacity transferhelper best266vs267; only allocation roles/copy-loop alignment differ broadly: targetselfRSI/maskR14/countRBP/endRDI, candidateRDI/RBP/R14/RSI. Borrowedsource copies32B opaque records into reuseborrowed dest onlywhenadequate, otherwiseallocate; ownedsource transfersptr,size,low63cap andclearssource without adding frees (callerpreparesdestination). Bitfields283B addsXOR/AND flagpreserving algebra; rawsignedword store removes that. Placementnew implicitcopy ctor268B (vsassignment266); naturalmemberMoveFrom268, inertremaining. Do not invent record internals/suffix or extra cleanup. Whole32Brecord extent/copy independently proved.

```cpp
#include <new>
// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Record {unsigned long long words[4];};
struct Array {Record* data;unsigned long long size;long long capacity;void MoveFrom(Array& source);};
// Transfers owned source storage; borrowed source records are copied into destination storage.
// Caller owns preparation/cleanup of the destination before this operation.
// 0x0000000140267810
void Array::MoveFrom(Array& sourceValue) {
 auto self=this;auto source=&sourceValue;
 if(source->capacity>=0) {
  auto data=source->data;self->capacity&=0x7fffffffffffffffull;self->data=data;self->size=source->size;self->capacity=source->capacity&0x7fffffffffffffffull;
  source->data=nullptr;source->size=0;source->capacity&=static_cast<long long>(0x8000000000000000ull);
 } else {
  self->size=0;
  auto first=source->data;auto end=first+source->size;auto count=end-first;
  if(static_cast<unsigned long long>(count)>(static_cast<unsigned long long>(self->capacity)&0x7fffffffffffffffull) || self->capacity>=0) {
   auto a=sub_0000000140BB4BD0();
   self->data=static_cast<Record*>(a->pVtbl->Alloc(a,count*32,16));self->capacity=count&0x7fffffffffffffffull;
  }
  auto output=self->data;
  for(auto p=first;p!=end;++p)new(output++)Record(*p);
  self->size=count;
 }
}

```
