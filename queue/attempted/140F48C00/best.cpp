struct A { virtual void f(); virtual void g(); void* a8; void* a10; };
struct B { virtual void g(); };
struct D : A, B { void f() override; void g() override; };
void sub_0000000140F481B0(unsigned long long nThis);   // 0x0000000140F481B0

// 0x0000000140F48C00
void sub_0000000140F48C00(unsigned long long nThis)
{
    sub_0000000140F481B0(nThis - 0x18);
}
void D::g() { a8 = 0; }
void D::f() { a10 = 0; }
D gD;
