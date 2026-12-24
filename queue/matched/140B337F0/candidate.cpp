int sub_0000000140B066F0(void* pStream, const void* pData, unsigned long long nSize); // 0x0000000140B066F0

// 0x0000000140B337F0
unsigned long long sub_0000000140B337F0(const void* pData, unsigned long long nSize, unsigned long long nCount, void* pStream)
{
    unsigned long long nTotal = nSize * nCount;
    return sub_0000000140B066F0(pStream, pData, nTotal) != 0 ? 0 : nTotal;
}
