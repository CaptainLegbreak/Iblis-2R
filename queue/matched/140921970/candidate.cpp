struct Unk140921970Inner
{
    void* a[8];
};

struct Unk140921970
{
    void* p00;                              // 0x00
    Unk140921970Inner tInner;               // 0x08
};

// 0x0000000140921970
Unk140921970* sub_0000000140921970(Unk140921970* pThis)
{
    pThis->p00 = nullptr;
    pThis->tInner = {};
    return pThis;
}
