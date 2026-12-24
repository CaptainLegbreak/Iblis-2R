struct C { char pad[8]; int n; };
struct B { char pad[0x148]; C* c; };
struct A { char pad[0xB8]; B* b; };
struct Obj { void* v; A* a; };
void sub_00000001410679C0(Obj* p, int n);   // 0x00000001410679C0
// iblis: differs the other unit declares it without parameters; this call passes the object in rcx and a count in edx

// 0x0000000141067990
void sub_0000000141067990(Obj* p)
{
    sub_00000001410679C0(p, p->a->b->c->n);
}
