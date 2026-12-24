#include <cstring>
struct Registry_14066C7B0{virtual void Slot0();};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
struct Element_1404CF790;
struct Vector_140534580{
    void ChangeArray(Element_1404CF790* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001404CF790
int* begin;int* end;int* capacity;};
[[noreturn]] void sub_0000000140177220(); // 0x0000000140177220
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3. The annotation records actual non-returning behavior absent from the older declaration.
// Inferred allocator-backed int vector reserve, using observed allocation function snapshot.
// 0x0000000140534580
void sub_0000000140534580(Vector_140534580* self,unsigned long long count){if(count>(unsigned long long)(self->capacity-self->begin)){if(count>0xffffffffull)sub_0000000140177220();auto size=self->end-self->begin;auto allocator=sub_000000014066C7B0();auto allocate=(*(void*(***)(Registry_14066C7B0*,unsigned long long,unsigned long long))allocator)[1];auto data=(int*)allocate(allocator,count*4,4);memcpy(data,self->begin,(char*)self->end-(char*)self->begin);self->ChangeArray((Element_1404CF790*)data, size, count);}}
