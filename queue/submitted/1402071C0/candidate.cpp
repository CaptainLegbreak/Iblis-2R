int sub_0000000140206780(void* p2, int* pOut1, int* pOut2, int nValue, void* p3);   // 0x0000000140206780

// 0x00000001402071C0
int sub_00000001402071C0(void* p1, void* p2, void* p3, void* p4, int nValue, int* pOut1, int* pOut2)
{
    *pOut1 = 0;
    *pOut2 = 0;
    return sub_0000000140206780(p2, pOut1, pOut2, nValue, p3);
}
