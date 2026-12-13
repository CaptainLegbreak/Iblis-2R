struct R { void* a; void* b; R(); };
class C {
public:
    virtual void v0(); virtual void v1();
    virtual R Get(void* p, void* z, int n);
    R Wrap(void** pp, int n);
};

// 0x0000000141142A30
R C::Wrap(void** pp, int n)
{
    return Get(*pp, 0, n);
}
