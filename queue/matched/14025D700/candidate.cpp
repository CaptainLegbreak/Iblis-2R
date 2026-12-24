// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Record {unsigned char bytes[44];};
struct Array { Record* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };
// Non-original explicit virtual-table view preserves the proven allocator ABI.
// 0x000000014025D700
void sub_000000014025D700(Array* self, unsigned long long required)
{
 if(required>self->capacity) {
  auto capacity=(self->capacity>>1)+self->capacity;
  if(capacity<required) capacity=required;
  self->capacity=capacity;
  auto a=sub_0000000140B3AC60();
  auto data=static_cast<Record*>(a->pVtbl->Alloc(a,capacity*44,16));
  auto out=data;
  for(auto p=self->data,end=p+self->size;p!=end;++p,++out) *out=*p;
  if(!self->notOwned) {
   auto old=self->data;
   auto alloc=sub_0000000140B3AC60();
   alloc->pVtbl->Free(alloc,old);
  }
  self->data=data;
  self->notOwned=0;
 }
}
