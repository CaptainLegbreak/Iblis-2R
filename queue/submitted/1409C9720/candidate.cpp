void* sub_00000001409C9760(void* pFirst, void* pSecond, void* pThird, void* pFourth, unsigned long long nSize, void* pSixth);   // 0x00000001409C9760
void* sub_00000001409C9B60(void* pFirst, void* pSecond, void* pThird, void* pFourth, unsigned long long nSize, void* pSixth);   // 0x00000001409C9B60

// 0x00000001409C9720
void* sub_00000001409C9720(void* pFirst, void* pSecond, void* pThird, void* pFourth, unsigned long long nSize, void* pSixth)
{
    if (nSize == 0x4000)
    {
        return sub_00000001409C9760(pFirst, pSecond, pThird, pFourth, nSize, pSixth);
    }
    return sub_00000001409C9B60(pFirst, pSecond, pThird, pFourth, nSize, pSixth);
}
