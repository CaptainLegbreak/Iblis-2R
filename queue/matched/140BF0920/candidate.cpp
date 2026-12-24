struct Obj;
typedef void (*Fn)(void* a, void* b, void* c, int n, void* x);
struct Obj { void* p0; Fn fn; void* p10; char b18[0x30]; char b48[0x28]; void* p70; };

// 0x0000000140BF0920
void sub_0000000140BF0920(Obj* o, const int* pn, void* x)
{
    o->fn(o->p70, o->b48, o->b18, *pn, x);
}
