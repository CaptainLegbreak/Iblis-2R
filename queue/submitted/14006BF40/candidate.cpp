// Copy-constructs the object into dst: the base constructor sets the base vtable (0x141717B20) and copies the flag,
// then the derived constructor installs its own vtable (0x141717C00).
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* const g_0000000141717C00[];   // 0x0000000141717C00
struct Obj { const void* const* vt; bool b; };

// 0x000000014006BF40
Obj* sub_000000014006BF40(const Obj* src, Obj* dst)
{
    dst->vt = g_0000000141717B20;
    dst->b = src->b;
    dst->vt = g_0000000141717C00;
    return dst;
}
