
#include <string.h>
#include <new>
struct Element_14026A110{char pad00[0x90];int n90;char pad94[0xC8];Element_14026A110(){memset(this,0,sizeof(*this));n90=-1;}};
struct Grow_0000000140268690{Element_14026A110* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_0000000140268690(Grow_0000000140268690*,unsigned long long); // 0x0000000140268690
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14024BE10(Grow_0000000140268690* self,Element_14026A110* first,Element_14026A110* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Element_14026A110));self->size=first+count-self->data;}}
inline void Resize(Grow_0000000140268690* array,unsigned long long size){if(size<array->size)Erase_14024BE10(array,array->data+size,array->data+array->size);else if(size>array->size){sub_0000000140268690(array,size);auto p=array->data+array->size;auto end=array->data+size;while(p!=end){new(p) Element_14026A110;++p;}array->size=size;}}
struct Context_14026A110{void* unused;Grow_0000000140268690* array;};
// 0x14026A110
Element_14026A110* sub_000000014026A110(Context_14026A110* context,const unsigned long long* count){Resize(context->array,*count);return context->array->data;}
