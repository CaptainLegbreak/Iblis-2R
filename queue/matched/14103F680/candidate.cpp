struct sub_000000014103F680_Result
{
    int nValue;
    sub_000000014103F680_Result(const sub_000000014103F680_Result& other);
};
typedef sub_000000014103F680_Result (*sub_000000014103F680_Fn)(void* pFirst, void* pSecond);
struct sub_000000014103F680_Source { void* pFirst; void* pUnused; void* pSecond; };

// 0x000000014103F680
void sub_000000014103F680(sub_000000014103F680_Source* pSource, void* pUnused, sub_000000014103F680_Fn pfn, int* pOut)
{
    *pOut = pfn(pSource->pFirst, pSource->pSecond).nValue;
}
