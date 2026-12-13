struct Result_141451EA0 { void* a; void* b; void* c; };

struct Inner_141451EA0
{
    virtual void v0(); virtual void v1();
    virtual Result_141451EA0 Get();
};

struct Obj_141451EA0
{
    void* vtbl;
    Inner_141451EA0* pInner;
    Result_141451EA0 Get();
};

// 0x0000000141451EA0
Result_141451EA0 Obj_141451EA0::Get()
{
    return pInner->Get();
}
