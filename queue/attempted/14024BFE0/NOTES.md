
## 2r-lanes0709-esk (esk), 2026-12-16 21:28:42

267B2diff raw signed capacity source, only emptybranch highbitmask temporaryRAX vsoriginalRCX. Known earlierbyte shrink24C1A0 has same2byte residue. First bitfield+HasSlack269B; raw signedword access with low63 mask and ownershipsign test recovers original CMPmemory,0 and home slots. Bitfield/union views didnothelp and are rejected; currentsource rawcapacity follows existing canonicalarray representations. Full body scalarcopies32bit entries then freesoldownedstorage, newcapacity=size, clearoldpointer/capacitywhenempty. No volatile/deadstore/regalias tricks.

```cpp
// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array {unsigned* data;unsigned long long size;long long capacity;};
inline bool HasSlack(Array* self){auto capacity=static_cast<unsigned long long>(self->capacity)&0x7fffffffffffffffull;return self->size<capacity;}
// 0x000000014024BFE0
void sub_000000014024BFE0(Array* self) {
 if(HasSlack(self) && self->capacity>=0) {
  auto count=self->size;
  if(count) {
   auto a=sub_0000000140BB4BD0();
   auto data=static_cast<unsigned*>(a->pVtbl->Alloc(a,count*4,16));
   auto output=data;
   for(auto p=self->data,end=p+self->size;p!=end;++p,++output)*output=*p;
   if(self->capacity>=0){auto old=self->data;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,old);}
   self->data=data;self->capacity=self->size&0x7fffffffffffffffull;
  } else {
   auto old=self->data;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,old);
   self->data=nullptr;self->capacity&=static_cast<long long>(0x8000000000000000ull);
  }
 }
}

```
