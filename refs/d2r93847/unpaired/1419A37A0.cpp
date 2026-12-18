struct sub_00000001419A37A0_Arg
{
    void* pValue;
    int nType;
};

void* sub_00000001419A35B0(void* pSelf, sub_00000001419A37A0_Arg* pArg);   // 0x00000001419A35B0

// 0x00000001419A37A0
void* sub_00000001419A37A0(void* pSelf, void** ppValue)
{
    sub_00000001419A37A0_Arg tArg;
    tArg.pValue = *ppValue;
    tArg.nType = 6;
    return sub_00000001419A35B0(pSelf, &tArg);
}
