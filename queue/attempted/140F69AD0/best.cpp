#include <intrin.h>
inline void* operator new(unsigned long long,void* p)noexcept{return p;}
struct Array_1407EA450;
bool sub_00000001407EA450(Array_1407EA450*,unsigned int); // 0x00000001407EA450
// Non-original observed intrusive shared-reference and array prefixes.
struct Control_F69AD0{virtual void Slot0();virtual void Destroy();volatile long refs;};
struct Ref_F69AD0{Control_F69AD0* pointer;Ref_F69AD0(const Ref_F69AD0& other){pointer=other.pointer;if(pointer)_InterlockedIncrement(&pointer->refs);}~Ref_F69AD0(){if(pointer&&_InterlockedExchangeAdd(&pointer->refs,-1)==1)pointer->Destroy();}};
struct Array_F69AD0{Ref_F69AD0* data;unsigned int size,capacity;};
// Replaces shared-reference contents, releasing old references before copying and retaining new ones.
// 0x0000000140F69AD0
void sub_0000000140F69AD0(Array_F69AD0* p,const Array_F69AD0* other){if(p->data!=other->data){Ref_F69AD0* end=p->data+p->size;long long index=(int)(0u-p->size);while(index<0){end[index].~Ref_F69AD0();++index;}p->size=0;if(other->data){unsigned long long count=other->size;if((unsigned int)count){if((unsigned int)count>p->capacity&&!sub_00000001407EA450((Array_1407EA450*)p,(unsigned int)count))return;Ref_F69AD0* begin=p->data;p->size=(unsigned int)count;Ref_F69AD0* current=begin;do{new(current)Ref_F69AD0(other->data[current-begin]);++current;}while(--count);}}}}
