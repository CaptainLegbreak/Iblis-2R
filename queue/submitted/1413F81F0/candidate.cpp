struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_000000014141E560();   // 0x000000014141E560
extern IProvider* g_0000000141E10A00;   // 0x0000000141E10A00

// 0x00000001413F81F0
void* sub_00000001413F81F0(void* pThis, void* pOut)
{
    if (!g_0000000141E10A00)
        sub_000000014141E560();
    g_0000000141E10A00->Get(pOut);
    return pOut;
}
