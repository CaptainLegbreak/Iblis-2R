#include <new>
typedef unsigned long long U64;
struct Entry { U64 words[2]; };
struct Array_140086020 { Entry* data; U64 count; U64 capacity:63; U64 external:1; };
struct Allocator { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
Allocator* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void* sub_0000000140086020(Array_140086020*,U64); // 0x0000000140086020
// Inferred typed array reserve/move; original class identity unknown.
// 0x0000000140085CB0
void sub_0000000140085CB0(Array_140086020* self)
{
 if(self->capacity<100){
  Entry* out=static_cast<Entry*>(sub_0000000140086020(self,100));
  Entry* first=self->data;Entry* last=first+self->count;Entry* dest=out;
  for(;first!=last;++dest,++first)*dest=*first;
  if(!self->external){auto old=self->data;sub_0000000140BB4BD0()->Free(old);}
  self->data=out;self->external=0;
 }
}

