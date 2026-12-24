struct D2UnknownIface
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141361430();   // 0x0000000141361430
extern D2UnknownIface* g_0000000141D21630;   // 0x0000000141D21630

// 0x0000000141362CF0
void* sub_0000000141362CF0(void* pThis, void* pOut)
{
    if (!g_0000000141D21630)
        sub_0000000141361430();
    g_0000000141D21630->Get(pOut);
    return pOut;
}
