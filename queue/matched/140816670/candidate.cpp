int sub_00000001408165B0(void* pArg1, bool bFlag);   // 0x00000001408165B0

// 0x0000000140816670
int sub_0000000140816670(void* pThis, void* pArg)
{
    return sub_00000001408165B0(pArg, true) ? 1000 : 0;
}
