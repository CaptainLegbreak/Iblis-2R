struct D2Interface14092C060Strc
{
    virtual void V00(); virtual void V01();
    virtual void V02(void* pArg1, void* pArg2, int nArg3);
};

extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

// 0x000000014092C0A0
void sub_000000014092C0A0(void* pArg1, void* pArg2, int nArg3)
{
    g_0000000141F25B80->V02(pArg1, pArg2, nArg3);
}
