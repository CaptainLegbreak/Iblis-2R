#include <cstring>
struct IAllocator_14053D7B0{virtual void Slot0();};
IAllocator_14053D7B0* sub_00000001406DC3E0(); // 0x00000001406DC3E0
struct Element_14053E030;
struct Vector_14053E030{
    void ChangeArray(Element_14053E030* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x000000014053E030
int* begin;int* end;int* capacity;};
[[noreturn]] void sub_00000001401B4B70(); // 0x00000001401B4B70
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3. The annotation records actual non-returning behavior absent from the older declaration.
// Inferred allocator-backed int vector reserve, using observed allocation function snapshot.
// 0x00000001405A2EB0
void sub_00000001405A2EB0(Vector_14053E030* self,unsigned long long count){if(count>(unsigned long long)(self->capacity-self->begin)){if(count>0xffffffffull)sub_00000001401B4B70();auto size=self->end-self->begin;auto allocator=sub_00000001406DC3E0();auto allocate=(*(void*(***)(IAllocator_14053D7B0*,unsigned long long,unsigned long long))allocator)[1];auto data=(int*)allocate(allocator,count*4,4);memcpy(data,self->begin,(char*)self->end-(char*)self->begin);self->ChangeArray((Element_14053E030*)data, size, count);}}
