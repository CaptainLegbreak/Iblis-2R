typedef void* (*sub_0000000140EFEF70_Fn)(void* pFirst, void* pSecond, void* pThird, bool bFlag);

// 0x0000000140EFEF70
void* sub_0000000140EFEF70(sub_0000000140EFEF70_Fn pfn, void* pFirst, void* pSecond, void* pThird, bool bFlag)
{
    return pfn(pFirst, pSecond, pThird, bFlag);
}
