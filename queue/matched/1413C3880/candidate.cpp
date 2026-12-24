struct Result_1413C3880 { void* a; void* b; void* c; };

struct Inner_1413C3880
{
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual Result_1413C3880 Get();
};

struct Obj_1413C3880
{
    void* vtbl;
    Inner_1413C3880* pInner;
    Result_1413C3880 Get();
};

// 0x00000001413C3880
Result_1413C3880 Obj_1413C3880::Get()
{
    return pInner->Get();
}
