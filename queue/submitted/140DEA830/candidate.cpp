struct A { virtual void a(); char pad[0x30]; };
struct B { virtual void b(); };
struct D : A, B { char pad[0x1D0 - 0x40]; int n; };

// 0x0000000140DEA830
int sub_0000000140DEA830(B* b)
{
    static_cast<D*>(b)->n = -1;
    return 0;
}
