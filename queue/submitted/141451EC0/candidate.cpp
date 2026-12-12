struct Result_141451EC0 { void* a; void* b; void* c; };

struct Inner_141451EC0
{
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual Result_141451EC0 Get();
};

struct Obj_141451EC0
{
    void* vtbl;
    Inner_141451EC0* pInner;
    Result_141451EC0 Get();
};

// 0x0000000141451EC0
Result_141451EC0 Obj_141451EC0::Get()
{
    return pInner->Get();
}
