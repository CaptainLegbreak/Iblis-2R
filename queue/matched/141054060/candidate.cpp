struct sub_0000000141054060_Range
{
    void* pFirst;
    unsigned long long nCount;
    sub_0000000141054060_Range() { pFirst = 0; nCount = 0; }
};
void* sub_0000000141053BB0(void* pFirst, void* pSecond, void* pThird, sub_0000000141054060_Range* pRange, void* pFourth);   // 0x0000000141053BB0
// iblis: differs the other unit declares it void() as an opaque callee; this caller passes five arguments

// 0x0000000141054060
void* sub_0000000141054060(void* pFirst, void* pSecond, void* pThird, void* pFourth)
{
    sub_0000000141054060_Range range;
    return sub_0000000141053BB0(pFirst, pSecond, pThird, &range, pFourth);
}
