struct sub_0000000140FBB3B0_Result
{
    int nValue;
    sub_0000000140FBB3B0_Result(const sub_0000000140FBB3B0_Result& other);
};
typedef sub_0000000140FBB3B0_Result (*sub_0000000140FBB3B0_Fn)(void* pFirst, void* pSecond);
struct sub_0000000140FBB3B0_Source { void* pFirst; void* pUnused; void* pSecond; };

// 0x0000000140FBB3B0
void sub_0000000140FBB3B0(sub_0000000140FBB3B0_Source* pSource, void* pUnused, sub_0000000140FBB3B0_Fn pfn, int* pOut)
{
    *pOut = pfn(pSource->pFirst, pSource->pSecond).nValue;
}
