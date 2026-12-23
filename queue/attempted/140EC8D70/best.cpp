// Best-effort source: same loop as 0x140EC9020 with one extra float scale
// (mulss xmm7, [rip+const] before the clamp); tail-call 0x140ED2F00 for edx == 0xc.
struct Ctx_140EC8D70 { char pad[0x100]; };
void sub_0000000140ED2F00(Ctx_140EC8D70* pThis, void* pDst, int nCount, int nStride, void* pSrc);   // 0x0000000140ED2F00

// 0x0000000140EC8D70
void sub_0000000140EC8D70(void* pDst, int nItemSize, void* pSrc, int nSrcStride, int nCount, int nDstStride, int nFlag)
{
    if (nItemSize == 0xc)
    {
        sub_0000000140ED2F00((Ctx_140EC8D70*)0, pDst, nSrcStride * 3, nDstStride, pSrc);
        return;
    }
    char* pOut = (char*)pDst;
    char* pIn = (char*)pSrc;
    long long nTotal = (long long)nItemSize * nSrcStride;
    char* pEnd = pOut + nTotal;
    if (pOut >= pEnd)
        return;
    do
    {
        char* q = pOut;
        char* s = pIn;
        for (int k = 0; k < 3; ++k)
        {
            float v = *(float*)s;
            s += 4;
            v *= 0.01f;   // scale constant from .rdata (extra mulss in original)
            if (v > 1.0f) v = 1.0f;
            if (v < 0.0f) v = 0.0f;
            *(float*)q = v;
            q += 4;
        }
        pIn += nDstStride;
        pOut += nItemSize;
    } while (pOut < pEnd);
}
