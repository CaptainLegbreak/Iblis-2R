void sub_0000000140F14CC0(void (*pfnCallback)());   // 0x0000000140F14CC0
struct Obj { void* p; void (*fn)(void (*)()); };

// 0x0000000140F14CA0
Obj* sub_0000000140F14CA0(Obj* o, void* p)
{
    o->p = p;
    o->fn = p == 0 ? 0 : sub_0000000140F14CC0;
    return o;
}
