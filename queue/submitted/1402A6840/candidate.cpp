
#include <string.h>
#include <new>
// non-original: opaque data-element storage view, sized by the observed native stride; field identities remain unknown.
struct Record_00000001402A44B0{char bytes[1921];};
struct Grow_00000001402A57C0{Record_00000001402A44B0* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_00000001402A57C0(Grow_00000001402A57C0*,unsigned long long); // 0x00000001402A57C0
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Grow_00000001402A57C0* self,Record_00000001402A44B0* first,Record_00000001402A44B0* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Record_00000001402A44B0));self->size=first+count-self->data;}}
inline void Resize(Grow_00000001402A57C0* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_00000001402A57C0(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Record_00000001402A44B0();++p;}array->size=size;}}
struct Context{void* unused;Grow_00000001402A57C0* array;};
// 0x1402A6840
Record_00000001402A44B0* sub_00000001402A6840(Context* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
