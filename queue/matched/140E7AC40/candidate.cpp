typedef void* (*sub_0000000140E7AC40_Fn)(void* pFirst, void* pSecond, void* pThird, bool bFlag);

// 0x0000000140E7AC40
void* sub_0000000140E7AC40(sub_0000000140E7AC40_Fn pfn, void* pFirst, void* pSecond, void* pThird, bool bFlag)
{
    return pfn(pFirst, pSecond, pThird, bFlag);
}
