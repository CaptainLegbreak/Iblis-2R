struct D2Interface14092C060Strc
{
    virtual void V00(); virtual void V01();
    virtual void V02(void* pArg1, void* pArg2, int nArg3);
};

extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

// 0x00000001408BAAD0
void sub_00000001408BAAD0(void* pArg1, void* pArg2, int nArg3)
{
    g_0000000141E36910->V02(pArg1, pArg2, nArg3);
}
