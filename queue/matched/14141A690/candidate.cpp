struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141419340();   // 0x0000000141419340
extern IProvider* g_0000000141E109C8;   // 0x0000000141E109C8

// 0x000000014141A690
void* sub_000000014141A690(void* pThis, void* pOut)
{
    if (!g_0000000141E109C8)
        sub_0000000141419340();
    g_0000000141E109C8->Get(pOut);
    return pOut;
}
