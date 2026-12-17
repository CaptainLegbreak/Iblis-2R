
## 2r-lanes0709-esk (esk), 2026-12-16 21:51:04

8-byte shrink specialization of prior24BFE0/24C1A0; best native-size2bytes solely emptybranch highbitmask constant/temp RAX vsRCX. Raw signedcapacity+HasSlack source baseline reproduces entirebody otherwise. C++14 default worsensvirtualcall operandload order (28/31diff); C++17 necessary. Grounded CopyRelease body specializedfromverified104860/2675C0: plaininline outlined180/176B; forceinline retains extraempty-pathcopy/guards333/318B. Not adopted. No deadstores/padding/referencealiases/volatile added. Bestdirectbody below.

```cpp
// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array {unsigned long long* data;unsigned long long size;long long capacity;};
inline bool HasSlack(Array* self){auto capacity=static_cast<unsigned long long>(self->capacity)&0x7fffffffffffffffull;return self->size<capacity;}
// 0x00000001402A3B10
void sub_00000001402A3B10(Array* self) {
 if(HasSlack(self) && self->capacity>=0) {
  auto count=self->size;
  if(count) {
   auto a=sub_0000000140BB4BD0();
   auto data=static_cast<unsigned long long*>(a->pVtbl->Alloc(a,count*8,16));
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
