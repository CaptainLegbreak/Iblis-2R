struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_000000014140FBA0();   // 0x000000014140FBA0
extern IProvider* g_0000000141E10940;   // 0x0000000141E10940

// 0x000000014140F8A0
void* sub_000000014140F8A0(void* pThis, void* pOut)
{
    if (!g_0000000141E10940)
        sub_000000014140FBA0();
    g_0000000141E10940->Get(pOut);
    return pOut;
}
