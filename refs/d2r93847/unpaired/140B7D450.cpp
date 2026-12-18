struct sub_0000000140B7D450_Span
{
    const void* pData;
    int nCount;
};

void* sub_0000000140B7D790(void* pArg1, void* pArg2, void* pArg3, sub_0000000140B7D450_Span* pSpan);   // 0x0000000140B7D790
extern const char g_00000001427DD270[];   // 0x00000001427DD270

// 0x0000000140B7D450
void* sub_0000000140B7D450(void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140B7D450_Span tSpan;
    tSpan.pData = g_00000001427DD270;
    tSpan.nCount = 1;
    return sub_0000000140B7D790(pArg1, pArg2, pArg3, &tSpan);
}
