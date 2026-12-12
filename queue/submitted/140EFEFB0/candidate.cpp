typedef void (*sub_0000000140EFEFB0_Fn)(void* pOut, void* pFirst, void* pSecond);

// 0x0000000140EFEFB0
void* sub_0000000140EFEFB0(sub_0000000140EFEFB0_Fn pfn, void* pOut, void* pFirst, void* pSecond)
{
    pfn(pOut, pFirst, pSecond);
    return pOut;
}
