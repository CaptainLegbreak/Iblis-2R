struct Unk140994540Inner
{
    void* a[8];
};

struct Unk140994540
{
    void* p00;                              // 0x00
    Unk140994540Inner tInner;               // 0x08
};

// 0x0000000140994540
Unk140994540* sub_0000000140994540(Unk140994540* pThis)
{
    pThis->p00 = nullptr;
    pThis->tInner = {};
    return pThis;
}
