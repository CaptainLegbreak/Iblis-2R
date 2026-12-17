#include <intrin.h>
#include <cstddef>
void* sub_00000001406732B0(void*,void*,void*); // 0x00000001406732B0
void* sub_00000001402256E0(void*,void*,void*); // 0x00000001402256E0
extern void* g_000000014173F398[]; // 0x000000014173F398
extern unsigned char g_0000000141EBE4B7; // 0x0000000141EBE4B7
struct Widget{void* vptr;char gap8[0x450];bool enabled;char gap459[0xff];void* data;void* end;void* cap;char text[0x52];bool textEnabled;char gap5C3[0x89];unsigned a,b;char gap654[0x14];bool c;char gap669[3];unsigned d;char gap670[0x130];void* x;void* y;void* z;};
// non-original: labelled compiler publication phase after vptr and eager snapshot of process policy before member initialization.
// Inferred widget constructor; pointer fields/layout grounded by native stores, original class identity unknown.
// 0x00000001406773B0
Widget* sub_00000001406773B0(Widget* self,void* a,void* b){sub_00000001406732B0(self,a,b);self->vptr=g_000000014173F398;self->data=nullptr;self->end=nullptr;self->cap=nullptr;sub_00000001402256E0(self->text,const_cast<char*>("Text"),self);auto initialize=[self](){self->x=nullptr;self->y=nullptr;self->z=nullptr;self->a=0;self->b=1;self->c=true;self->d=1;self->textEnabled=true;_ReadWriteBarrier();};if(g_0000000141EBE4B7){initialize();self->enabled=true;}else initialize();return self;}




