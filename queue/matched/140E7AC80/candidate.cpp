typedef void (*sub_0000000140E7AC80_Fn)(void* pOut, void* pFirst, void* pSecond);

// 0x0000000140E7AC80
void* sub_0000000140E7AC80(sub_0000000140E7AC80_Fn pfn, void* pOut, void* pFirst, void* pSecond)
{
    pfn(pOut, pFirst, pSecond);
    return pOut;
}
