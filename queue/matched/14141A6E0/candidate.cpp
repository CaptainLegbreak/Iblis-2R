struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141419340();   // 0x0000000141419340
extern IProvider* g_0000000141E109C0;   // 0x0000000141E109C0

// 0x000000014141A6E0
void* sub_000000014141A6E0(void* pThis, void* pOut)
{
    if (!g_0000000141E109C0)
        sub_0000000141419340();
    g_0000000141E109C0->Get(pOut);
    return pOut;
}
