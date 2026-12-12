struct Handle { void* p; };
struct Obj { void* v; void* p; };
void sub_0000000140574330(Handle* h);   // 0x0000000140574330

// 0x00000001405C0DD0
void sub_00000001405C0DD0(Obj* o, Handle h)
{
    h.p = o->p;
    sub_0000000140574330(&h);
}
