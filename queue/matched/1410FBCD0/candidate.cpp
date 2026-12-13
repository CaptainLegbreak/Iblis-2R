typedef void (*Fn)(void* ctx, void* a, void* b, void* c, void* d);
struct Obj { void* v; Fn fn; char x10[0x28]; char x38[0x40]; void* ctx; };

// 0x00000001410FBCD0
void sub_00000001410FBCD0(Obj* o, void* a, void* b)
{
    o->fn(o->ctx, a, b, o->x38, o->x10);
}
