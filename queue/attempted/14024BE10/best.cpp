
#include <string.h>
struct Array{unsigned short* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_000000014024BD10(Array*,unsigned long long); // 0x000000014024BD10
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Array* self,unsigned short* first,unsigned short* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(unsigned short));self->size=first+count-self->data;}}
inline void Construct_14024BE10(unsigned short* first,unsigned short* last){memset(first,0,(last-first)*sizeof(unsigned short));}
// 0x000000014024BE10
void sub_000000014024BE10(Array* self,unsigned long long size){if(size<self->size)Erase_14024BE10(self,self->data+size,self->data+self->size);else if(size>self->size){sub_000000014024BD10(self,size);Construct_14024BE10(self->data+self->size,self->data+size);self->size=size;}}
