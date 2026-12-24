typedef void (*Fn)(void*, void*, void*, void*);
struct Obj { void* v; Fn fn; char a[0x28]; char b[0x28]; char c[0x20]; void* p80; };

// 0x000000014109E310
void sub_000000014109E310(Obj* o)
{
    o->fn(o->p80, o->c, o->b, o->a);
}
