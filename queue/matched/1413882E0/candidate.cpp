void sub_0000000140519ED8();   // 0x0000000140519ED8
void sub_0000000141382A20(void* pObject, void (*pfnCallback)(), void* pArg, unsigned short* pValue);   // 0x0000000141382A20

// 0x00000001413882E0
void sub_00000001413882E0(void* pObject, unsigned short nValue, void* pArg)
{
    sub_0000000141382A20(pObject, sub_0000000140519ED8, pArg, &nValue);
}
