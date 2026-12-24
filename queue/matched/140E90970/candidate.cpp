void sub_0000000140E90990(void (*pfnCallback)());   // 0x0000000140E90990
struct Obj { void* p; void (*fn)(void (*)()); };

// 0x0000000140E90970
Obj* sub_0000000140E90970(Obj* o, void* p)
{
    o->p = p;
    o->fn = p == 0 ? 0 : sub_0000000140E90990;
    return o;
}
