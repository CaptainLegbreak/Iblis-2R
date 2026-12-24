struct Result_1413AD490 { void* a; void* b; void* c; };

struct Inner_1413AD490
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual Result_1413AD490 Get();
};

struct Obj_1413AD490
{
    void* vtbl;
    Inner_1413AD490* pInner;
    Result_1413AD490 Get();
};

// 0x00000001413AD490
Result_1413AD490 Obj_1413AD490::Get()
{
    return pInner->Get();
}
