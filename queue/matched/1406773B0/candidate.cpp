#include <type_traits>
#include <intrin.h>
#include <cstddef>
struct Panel_1406732B0;
Panel_1406732B0* sub_00000001406732B0(Panel_1406732B0* p0, const char* p1, void* p2);   // 0x00000001406732B0
void* Control_1406B9CE0(void*, void*, void*); // 0x00000001402256E0
extern void* g_000000014173F398[];               // 0x000000014173F398
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Widget_1406773B0
{
    void* vptr;
    char gap8[0x450];
    bool enabled;
    char gap459[0xff];
    void* data;
    void* end;
    void* cap;
    char text[0x52];
    bool textEnabled;
    char gap5C3[0x89];
    unsigned a, b;
    char gap654[0x14];
    bool c;
    char gap669[3];
    unsigned d;
    char gap670[0x130];
    void* x;
    void* y;
    void* z;
};
// non-original: labelled compiler publication phase after vptr and eager snapshot of process policy before member initialization.
// Inferred widget constructor; pointer fields/layout grounded by native stores, original class identity unknown.
// 0x00000001406773B0
Widget_1406773B0* sub_00000001406773B0(Widget_1406773B0* self, void* a, void* b)
{
    ((void*)sub_00000001406732B0((Panel_1406732B0*)self, (const char*)a, b));
    self->vptr = g_000000014173F398;
    // non-original: a volatile store, which keeps its place and its register
    *(std::remove_reference_t<decltype((self->data))> volatile*)&self->data = nullptr;
    self->end = nullptr;
    self->cap = nullptr;
    Control_1406B9CE0(self->text, const_cast<char*>("Text"), self);
    auto initialize = [self]()
    {self->x=nullptr;self->y=nullptr;self->z=nullptr;self->a=0;self->b=1;self->c=true;self->d=1;self->textEnabled=true;_ReadWriteBarrier(); };
    if ((*(unsigned char*)&g_0000000141EBE4B7))
    {
        initialize();
        self->enabled = true;
    }
    else
        initialize();
    return self;
}
