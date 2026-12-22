// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Record {float n00; float n04; float n08; float n0C; void* p10; Record(const Record& t) : n00(t.n00), n04(t.n04), n08(t.n08), n0C(t.n0C), p10(t.p10) {} };
struct Array { Record* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };
// Non-original explicit virtual-table view preserves the proven allocator ABI.
// 0x00000001406030C0
void sub_00000001406030C0(Array* self, unsigned long long required)
{
 if(required>self->capacity) {
  auto capacity=(self->capacity>>1)+self->capacity;
  if(capacity<required) capacity=required;
  self->capacity=capacity;
  auto a=sub_0000000140BB4BD0();
  auto data=static_cast<Record*>(a->pVtbl->Alloc(a,capacity*24,16));
  auto out=data;
  Record* p=self->data; Record* end=self->data+self->size;
  while(p!=end) { ::new ((void*)out) Record(*p); ++p; ++out; }
  if(!self->notOwned) {
   auto old=self->data;
   auto alloc=sub_0000000140BB4BD0();
   alloc->pVtbl->Free(alloc,old);
  }
  self->data=data;
  self->notOwned=0;
 }
}
