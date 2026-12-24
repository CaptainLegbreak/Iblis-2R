struct Obj { void* p; int n; void* q; bool f; };

// 0x00000001412A94F0
Obj* sub_00000001412A94F0(Obj* o, void* p, void* unused, void* q, bool f)
{
    o->p = p;
    o->n = 0;
    o->q = q;
    o->f = f;
    return o;
}
