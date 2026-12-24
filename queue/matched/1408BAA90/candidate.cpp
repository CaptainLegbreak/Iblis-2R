struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual int Virtual01(void* pArg, int nValue);
};

extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

// 0x00000001408BAA90
int sub_00000001408BAA90(void* pArg, int nValue)
{
    if (!pArg)
    {
        return 0;
    }

    return g_0000000141E36910->Virtual01(pArg, nValue);
}
