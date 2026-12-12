struct C { char pad[0x47B8]; int n; };
struct B { C* c; };
struct A { char pad[0x18]; B* b; };
struct Obj { char pad[0x1B4]; int n; char pad2[8]; A* a; };

// 0x0000000140E38620
int sub_0000000140E38620(Obj* o, const int* pv)
{
    A* a = o->a;
    int v = *pv;
    o->n = v;
    if (a)
        a->b->c->n = v;
    return 0;
}
