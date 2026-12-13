typedef void (*Fn)(void* ctx, void* a, void* b, void* c, bool d, void* e, int f);
struct Obj { void* p0; Fn fn; void* ctx; };

// 0x0000000140B2F290
void sub_0000000140B2F290(Obj* o, void* b, void* c)
{
    o->fn(o->ctx, 0, b, c, false, 0, 0);
}
