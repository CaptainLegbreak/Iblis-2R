int sub_0000000140AE27A0(void* p, int n); // 0x0000000140AE27A0

// 0x0000000140AFB3C0
bool sub_0000000140AFB3C0(void* p, const int* pPair)
{
    return sub_0000000140AE27A0(p, pPair[0]) == pPair[1];
}
