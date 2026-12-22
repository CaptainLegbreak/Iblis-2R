// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array {unsigned short* data;unsigned long long size;long long capacity;};
inline void Drop(Array* self){if(self->capacity>=0){auto old=self->data;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,old);}}
inline bool HasSlack(Array* self){auto capacity=static_cast<unsigned long long>(self->capacity)&0x7fffffffffffffffull;return self->size<capacity;}
// 0x000000014024BC00
void sub_000000014024BC00(Array* self) {
 if(HasSlack(self) && self->capacity>=0) {
  auto count=self->size;
  if(count) {
   auto a=sub_0000000140BB4BD0();
   auto data=static_cast<unsigned short*>(a->pVtbl->Alloc(a,count*2,16));
   auto output=data;
   for(auto p=self->data,end=p+self->size;p!=end;++p,++output)*output=*p;
   if(self->capacity>=0){auto old=self->data;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,old);}
   self->data=data;self->capacity=self->size&0x7fffffffffffffffull;
  } else {
   Drop(self);
   self->data=nullptr;self->capacity&=static_cast<long long>(0x8000000000000000ull);
  }
 }
}
