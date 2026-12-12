struct Obj { int n; char pad[0xC]; void* p; };
typedef int (*Fn)(int, void*);

// 0x0000000141088190
void sub_0000000141088190(Obj* o, void* unused, Fn fn, int* out)
{
    *out = fn(o->n, o->p);
}
