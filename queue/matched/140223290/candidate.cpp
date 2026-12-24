
#include <string.h>
#include <new>
struct Element_140223290{char pad00[0x90];int n90;char pad94[0xC8];Element_140223290(){memset(this,0,sizeof(*this));n90=-1;}};
struct Grow_00000001402217B0{Element_140223290* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_00000001402217B0(Grow_00000001402217B0*,unsigned long long); // 0x00000001402217B0
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_140206AC0(Grow_00000001402217B0* self,Element_140223290* first,Element_140223290* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_140223290));self->size=first+count-self->data;}}
inline void Resize(Grow_00000001402217B0* array,unsigned long long size){if(size<array->size)Erase_140206AC0(array,array->data+size,array->data+array->size);else if(size>array->size){sub_00000001402217B0(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_140223290;++p;}array->size=size;}}
struct Context_140223290{void* unused;Grow_00000001402217B0* array;};
// 0x140223290
Element_140223290* sub_0000000140223290(Context_140223290* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
