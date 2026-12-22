void sub_00000001409A9A60(void* pThis);   // 0x00000001409A9A60
void Apply(void* pThis, void* pArg);   // 0x00000001409A9990

// 0x00000001409A9960
void sub_00000001409A9960(void* pThis, void* pArg)
{
    sub_00000001409A9A60(pThis);
    Apply(pThis, pArg);
}
