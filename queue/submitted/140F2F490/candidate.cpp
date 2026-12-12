struct S { char pad[0x10]; int n; };
class C {
public:
    virtual void v0();
    virtual void call(void* a, S* s, void* z, int n);
};

// 0x0000000140F2F490
void sub_0000000140F2F490(C* c, void* a, S* s)
{
    c->call(a, s, 0, s->n);
}
