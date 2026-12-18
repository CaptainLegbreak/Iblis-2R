void sub_0000000140CD6600();   // 0x0000000140CD6600
void* sub_0000000140CCF9A0(void* pArg1, void* pArg2, void (*pfCallback)(), void* pArg3, int nArg4, int nArg5);   // 0x0000000140CCF9A0

// 0x0000000140CCFB40
void* sub_0000000140CCFB40(void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5)
{
    return sub_0000000140CCF9A0(pArg1, pArg2, sub_0000000140CD6600, pArg3, nArg4, nArg5);
}
