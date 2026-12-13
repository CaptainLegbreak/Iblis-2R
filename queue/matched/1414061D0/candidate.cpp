struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141406AB0();   // 0x0000000141406AB0
extern IProvider* g_0000000141E10928;   // 0x0000000141E10928

// 0x00000001414061D0
void* sub_00000001414061D0(void* pThis, void* pOut)
{
    if (!g_0000000141E10928)
        sub_0000000141406AB0();
    g_0000000141E10928->Get(pOut);
    return pOut;
}
