#include <cstring>
struct Range_1409AE420{void** first;void** last;};
struct Array_1409AE420{void** data;unsigned long long size;};
void sub_000000014091AD50(Array_1409AE420*,Range_1409AE420*,void**,unsigned long long); // 0x000000014091AD50
struct Object_1409AE420{char unknown[0xA0];Array_1409AE420 array;};
// Inferred append from range, filling split output spans returned by the grow helper.
// 0x00000001409AE420
Object_1409AE420* sub_00000001409AE420(Object_1409AE420* self,const Range_1409AE420* source){auto first=source->first;auto last=source->last;Range_1409AE420 out;sub_000000014091AD50(&self->array,&out,self->array.data+self->array.size,last-first);auto count=out.last-out.first;if(count){memcpy(out.first,first,(unsigned long long)count*8);first+=count;}memcpy(out.last,first,(unsigned long long)(last-first)*8);return self;}
