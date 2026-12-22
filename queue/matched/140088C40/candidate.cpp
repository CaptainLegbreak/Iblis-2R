// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>
#include <utility>
struct IAllocator_415AEB00 {virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct AllocatorABI_140088C40 {virtual void S0();virtual void* Allocate(unsigned long long,unsigned);};
inline char* Allocate_140088C40(unsigned long long n){return (char*)reinterpret_cast<AllocatorABI_140088C40*>(sub_0000000140BB4BD0())->Allocate(n,16);}
struct String_140088C40 {char* data;unsigned long long size;unsigned long long capacity:63;unsigned long long borrowed:1;char* End(){return size+data;}void Terminate(){*End()=0;}};
inline void Select_140088C40(String_140088C40* self,String_140088C40* other,String_140088C40*& smaller,String_140088C40*& larger){smaller=self;larger=other;if(other->size<=self->size){smaller=other;larger=self;}}
// non-original: allocator physical view names its proved allocation slot omitted by the older erased declaration.
// 0x0000000140088C40
void sub_0000000140088C40(String_140088C40* self,String_140088C40* other){
 if(!self->borrowed&&!other->borrowed){std::swap(self->data,other->data);std::swap(self->size,other->size);auto n=self->capacity;self->capacity=other->capacity;other->capacity=n;return;}
 String_140088C40* smaller;String_140088C40* larger;Select_140088C40(self,other,smaller,larger);
 if(self->size<=other->capacity&&other->size<=self->capacity){auto p=smaller->data;
  // non-original: a use of the other string that leaves no code.
  if(other){_ReadWriteBarrier();}
  auto end=p+smaller->size;auto q=larger->data;for(;p!=end;++p,++q)std::swap(*p,*q);auto remain=larger->size-(unsigned long long)(q-larger->data);if(remain)memcpy(smaller->End(),q,remain);}
 else if(larger->borrowed){auto fresh=Allocate_140088C40(larger->size+1);if(larger->size)memcpy(fresh,larger->data,larger->size);if(smaller->size)memcpy(larger->data,smaller->data,smaller->size);if(!smaller->borrowed){auto data=smaller->data;sub_0000000140BB4BD0()->Free(data);}smaller->data=fresh;smaller->borrowed=0;smaller->capacity=larger->size;}
 else {auto fresh=Allocate_140088C40(smaller->size+1);if(smaller->size)memcpy(fresh,smaller->data,smaller->size);auto incoming=larger->data;smaller->borrowed=0;smaller->data=incoming;smaller->capacity=larger->capacity;larger->borrowed=0;larger->data=fresh;larger->capacity=smaller->size;}
 std::swap(self->size,other->size);
 // non-original: as above.
 if(other){_ReadWriteBarrier();}
 self->Terminate();other->Terminate();
}
