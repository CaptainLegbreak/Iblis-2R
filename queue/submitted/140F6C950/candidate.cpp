// Calls the given function with the remaining arguments and returns its first argument.
typedef void (*sub_0000000140F6C950_Fn)(void* pFirst, void* pSecond, void* pThird, int nFourth, int nFifth);

// 0x0000000140F6C950
void* sub_0000000140F6C950(sub_0000000140F6C950_Fn pFn, void* pFirst, void* pSecond, void* pThird, int nFourth, int nFifth)
{
    pFn(pFirst, pSecond, pThird, nFourth, nFifth);
    return pFirst;
}
