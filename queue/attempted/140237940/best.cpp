#include <cstring>
struct String_140035890 {
 char* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; char local[16];
};
void sub_000000014005CEC0(String_140035890*,unsigned long long); // 0x000000014005CEC0
// 0x0000000140237940
String_140035890* sub_0000000140237940(String_140035890* self,String_140035890* source)
{
 self->size=0;self->data=self->local;self->capacity=15;self->notOwned=1;self->data[0]=0;
 auto data=source->data;
 if(!source->notOwned) {
  self->data=data;self->notOwned=0;self->size=source->size;self->capacity=source->capacity;
  source->capacity=31;source->notOwned=1;
 } else {
  auto size=source->size;
  self->capacity=31;
  sub_000000014005CEC0(self,size);
  if(size) std::memcpy(self->data,data,size);
  self->data[size]=0;self->size=size;
 }
 return self;
}
