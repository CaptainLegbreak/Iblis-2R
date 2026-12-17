
## 2r-lanes0709-esk (esk), 2026-12-16 20:21:01

Tagged-capacity32-bit-element array move/copy helper.255 vs256B baseline with same branch/operation structure but widespread saved-register cycle (selfRDI/maskRBP/countR14/endRSI versus originalselfRSI/maskR14/countRBP/endRDI), virtual allocation target-load form differs, scalar-loop destinationRCX versus originalRAX. Source owns-positive move, negative-tag source copy; destination capacity/flag allocation condition copied literally from original. Opaque32-bit element with explicit value copy-constructor is a source hypothesis for observed scalar construction; no value-transforming operations. Placement<new> uses persisted pinned headers. C++14/17, membermethod vsfreefunc, cachedsourceptr/size_t count, allocator wrapper, scalar CopyRange helper all255B and do not improve. No padding, flags, volatile, direct cl, or actual game run. Fullsource below; guessed element type/class should be reviewed if revisiting.

```cpp
// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Opaque32-bit engine element, explicit copy construction models observed scalar element copies.
inline void* AllocateElements(unsigned long long bytes){auto allocator=sub_0000000140BB4BD0();return allocator->Alloc(bytes,16);}
struct Element {unsigned value;Element(const Element& other):value(other.value){}};
inline Element* CopyRange(Element* first,Element* last,Element* destination){while(first!=last){new(destination) Element(*first);++first;++destination;}return destination;}
struct Array {Element* data;unsigned long long size,capacity;void AssignMove(Array&);};
// Move owning storage; copy borrowed storage into an owned allocation.
// 0x000000014024D5D0
void Array::AssignMove(Array& source){Array* self=this;Array* other=&source;const unsigned long long mask=0x7fffffffffffffffull;if((long long)other->capacity>=0){auto data=other->data;self->capacity&=mask;self->data=data;self->size=other->size;self->capacity=other->capacity&mask;other->data=nullptr;other->size=0;other->capacity&=~mask;}else{self->size=0;auto first=other->data;auto last=first+other->size;unsigned long long count=last-first;if((unsigned long long)count>(self->capacity&mask)||(long long)self->capacity>=0){self->data=static_cast<Element*>(AllocateElements(count*sizeof(Element)));self->capacity=count&mask;}CopyRange(first,last,self->data);self->size=count;}}

```
