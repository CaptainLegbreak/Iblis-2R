// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slot0;
    void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array
{
    unsigned long long* next;
    unsigned long long size;
    long long capacity;
};
inline bool HasSlack(Array* self)
{
    auto capacity = static_cast<unsigned long long>(self->capacity) & 0x7fffffffffffffffull;
    return self->size < capacity;
}
// 0x00000001402A3B10
void sub_00000001402A3B10(Array* self) {
 if(HasSlack(self) && self->capacity>=0) {
  auto count=self->size;
  if(count) {
   auto a=sub_0000000140BB4BD0();
   auto next=static_cast<unsigned long long*>(a->pVtbl->Alloc(a,count*8,16));
   auto output=next;
   for(auto p=self->next,end=p+self->size;p!=end;++p,++output)*output=*p;
   if(self->capacity>=0){auto old=self->next;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,old);}
   self->next=next;self->capacity=self->size&0x7fffffffffffffffull;
  } else {
   if(self->capacity>=0){auto old=self->next;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,old);}
   self->next=nullptr;self->capacity&=static_cast<long long>(0x8000000000000000ull);
  }
 }
}
