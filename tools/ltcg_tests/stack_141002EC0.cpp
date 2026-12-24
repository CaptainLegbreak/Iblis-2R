struct Source_141002EC0
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_141002EC0
{
    int nA;   // 0x00
    int nB;   // 0x04
    int nC;   // 0x08
    int nD;   // 0x0C
};
struct Range_141002EC0
{
    Result_141002EC0* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_00000001410050D0(void* p1, void* pSource, void* p3, void* p4, void* pFirst, void* pSecond, int nFlags, bool nDropped, void* pExtra);   // 0x00000001410050D0

// Runs 0x1410050D0 over the source with two ranges that both start at 0 and share one zeroed 16-byte result.
// 0x0000000141002EC0
void* sub_0000000141002EC0(void* p1, Source_141002EC0* pSource, void* p3, void* p4, int nFlags_p, void* pExtra)
{
    int nFlags = nFlags_p;
    Result_141002EC0 tResult = {};
    Range_141002EC0 tFirst = {&tResult, pSource->nCount, 0};
    Range_141002EC0 tSecond = {&tResult, pSource->nCount, 0};
    return sub_00000001410050D0(p1, reinterpret_cast<void*>(pSource), p3, p4, reinterpret_cast<void*>(&tFirst), reinterpret_cast<void*>(&tSecond), nFlags, nFlags, pExtra);
}
