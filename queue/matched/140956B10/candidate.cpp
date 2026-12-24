void* sub_0000000140956B50(void* pFirst, void* pSecond, void* pThird, void* pFourth, unsigned long long nSize, void* pSixth);   // 0x0000000140956B50
void* sub_0000000140956F50(void* pFirst, void* pSecond, void* pThird, void* pFourth, unsigned long long nSize, void* pSixth);   // 0x0000000140956F50

// 0x0000000140956B10
void* sub_0000000140956B10(void* pFirst, void* pSecond, void* pThird, void* pFourth, unsigned long long nSize, void* pSixth)
{
    if (nSize == 0x4000)
    {
        return sub_0000000140956B50(pFirst, pSecond, pThird, pFourth, nSize, pSixth);
    }
    return sub_0000000140956F50(pFirst, pSecond, pThird, pFourth, nSize, pSixth);
}
