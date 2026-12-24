struct R { void* a; void* b; };
class A { public: virtual void a0(); char pad[0x84]; int n; char pad2[4]; };
class B { public: virtual R Get(); };
class Outer : public A, public B {
public:
    R Get();
    R Make(int n);   // 0x00000001413D03C0
};

// 0x00000001413C82E0
R Outer::Get()
{
    return Make(n);
}
