struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual int Virtual01(void* pArg, int nValue);
};

extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

// 0x000000014092C060
int sub_000000014092C060(void* pArg, int nValue)
{
    if (!pArg)
    {
        return 0;
    }

    return g_0000000141F25B80->Virtual01(pArg, nValue);
}
