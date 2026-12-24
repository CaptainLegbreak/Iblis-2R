// Calls the given function with the remaining arguments and returns its first argument.
typedef void (*sub_0000000140EE8620_Fn)(void* pFirst, void* pSecond, void* pThird, int nFourth, int nFifth);

// 0x0000000140EE8620
void* sub_0000000140EE8620(sub_0000000140EE8620_Fn pFn, void* pFirst, void* pSecond, void* pThird, int nFourth, int nFifth)
{
    pFn(pFirst, pSecond, pThird, nFourth, nFifth);
    return pFirst;
}
