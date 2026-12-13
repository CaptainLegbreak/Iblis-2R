struct sub_0000000140D1D260_Temp
{
    sub_0000000140D1D260_Temp() {}

    void* p00; void* p08; void* p10; void* p18; void* p20; void* p28;
    void* p30; void* p38; void* p40; void* p48; void* p50; void* p58;
};

sub_0000000140D1D260_Temp sub_0000000140D255D0(void* pArg2, void* pArg3, void* pObject);   // 0x0000000140D255D0
void sub_0000000140D1E860(void* pList, const sub_0000000140D1D260_Temp& tItem);   // 0x0000000140D1E860

// 0x0000000140D1D260
void sub_0000000140D1D260(char* pObject, void* pArg2, void* pArg3)
{
    sub_0000000140D1E860(pObject + 0x48, sub_0000000140D255D0(pArg2, pArg3, pObject));
}
