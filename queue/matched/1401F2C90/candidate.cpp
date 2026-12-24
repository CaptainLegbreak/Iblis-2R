#include <cstring>
struct String_1400357E0 {
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
 char* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; char local[16];
};
// 0x00000001401F2C90
String_1400357E0* sub_00000001401F2C90(String_1400357E0* self,String_1400357E0* source)
{
 self->size=0;self->data=self->local;self->capacity=15;self->notOwned=1;self->data[0]=0;
 auto data=source->data;
 if(!source->notOwned) {
  self->data=data;self->notOwned=0;self->size=source->size;self->capacity=source->capacity;
  source->capacity=31;source->notOwned=1;
 } else {
  auto size=source->size;
  self->capacity=31;
  self->reserve(size);
  if(size) std::memcpy(self->data,data,size);
  self->data[size]=0;self->size=size;
 }
 return self;
}
