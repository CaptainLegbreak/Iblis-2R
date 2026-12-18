// D2RLoader overwrote the first 9 bytes (sub rsp, 0x38 and the load of the fifth argument); match.py does not compare them.

void* sub_0000000140076EB0(void* pContext, void* pArg1, int nArg2, void* pArg3, int nArg4, void* pArg5);   // 0x0000000140076EB0

// 0x0000000140076890
void* sub_0000000140076890(void* pArg1, int nArg2, void* pArg3, int nArg4, void* pArg5)
{
    return sub_0000000140076EB0(nullptr, pArg1, nArg2, pArg3, nArg4, pArg5);
}
