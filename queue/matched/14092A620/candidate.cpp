#include <new>
struct Object_140932020;
struct Object_140932020
{
    Object_140932020();   // 0x0000000140932020
};
void* sub_00000001403264A0(void*); // 0x00000001403264A0
struct Slot_14092A620{char unknown[16];};
struct Tail_14092A620{Slot_14092A620 slots[4];float scale;void* a;void* b;void* c;void* d;void* e;void* f;Tail_14092A620(){auto p=slots;for(unsigned long long count=4;count;--count,++p)sub_00000001403264A0(p);a=nullptr;b=nullptr;c=nullptr;d=nullptr;e=nullptr;f=nullptr;scale=1.f;}};
struct Object_14092A620{int n0;int gap4;int n8;char gapC[0xC];void* p18;int n20,n24;bool b28;char pad29[7];bool b30;char gap31[7];char nested[0x140];Tail_14092A620 tail;};
// Inferred composed object constructor with four16B members and trailing state.
// 0x000000014092A620
Object_14092A620* sub_000000014092A620(Object_14092A620* self){self->n8=-1;self->n0=0;self->p18=nullptr;self->n20=0;self->b28=false;self->b30=false;self->n24=-1;((void*)new ((Object_140932020*)self->nested) Object_140932020());new(&self->tail)Tail_14092A620();return self;}
