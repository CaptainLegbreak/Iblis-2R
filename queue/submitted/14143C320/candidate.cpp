struct Result_14143C320 { void* a; void* b; void* c; };

struct Inner_14143C320
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual Result_14143C320 Get();
};

struct Obj_14143C320
{
    void* vtbl;
    Inner_14143C320* pInner;
    Result_14143C320 Get();
};

// 0x000000014143C320
Result_14143C320 Obj_14143C320::Get()
{
    return pInner->Get();
}
