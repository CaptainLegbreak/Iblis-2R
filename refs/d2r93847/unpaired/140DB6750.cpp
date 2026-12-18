// String equality through 0x14007C080 (compare of two ranges, flags 0, the first end given twice): true when it reports 0. Written from the
// disassembly.

struct sub_0000000140DB6750_Range
{
    const char* pBegin;                              // +0x00
    const char* pEnd;                                // +0x08
};

int sub_000000014007C080(const char* pFirstBegin, const char* pFirstEnd, int nFlags, const char* pFirstLimit, const char* pSecondBegin, const char* pSecondEnd);   // 0x000000014007C080

// 0x0000000140DB6750
bool sub_0000000140DB6750(const sub_0000000140DB6750_Range* pFirst, const sub_0000000140DB6750_Range* pSecond)
{
    return sub_000000014007C080(pFirst->pBegin, pFirst->pEnd, 0, pFirst->pEnd, pSecond->pBegin, pSecond->pEnd) == 0;
}
