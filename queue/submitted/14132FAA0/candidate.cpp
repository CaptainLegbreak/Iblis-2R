struct Obj { void* p; int n; void* q; bool f; };

// 0x000000014132FAA0
Obj* sub_000000014132FAA0(Obj* o, void* p, void* unused, void* q, bool f)
{
    o->p = p;
    o->n = 0;
    o->q = q;
    o->f = f;
    return o;
}
