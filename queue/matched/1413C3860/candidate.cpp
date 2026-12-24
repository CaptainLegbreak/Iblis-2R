struct Result_1413C3860 { void* a; void* b; void* c; };

struct Inner_1413C3860
{
    virtual void v0(); virtual void v1();
    virtual Result_1413C3860 Get();
};

struct Obj_1413C3860
{
    void* vtbl;
    Inner_1413C3860* pInner;
    Result_1413C3860 Get();
};

// 0x00000001413C3860
Result_1413C3860 Obj_1413C3860::Get()
{
    return pInner->Get();
}
