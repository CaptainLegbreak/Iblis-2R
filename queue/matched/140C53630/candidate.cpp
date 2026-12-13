struct Pair { void* a; void* b; };
struct Obj { void* p0; void* p8; };
void sub_0000000140C49BF0(void* a, Pair* p, void* c);   // 0x0000000140C49BF0

// 0x0000000140C53630
void sub_0000000140C53630(Obj* o, const Pair* p, void** q)
{
    Pair t;
    t.a = p->a;
    t.b = p->b;
    sub_0000000140C49BF0(o->p8, &t, *q);
}
