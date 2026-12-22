// std::codecvt<char16_t, char, mbstate_t>::do_length shape: counts how many bytes of [pFirst, pLast) convert to at
// most nCount char16_t units, converting one unit at a time through do_in (0x14132E2F0).
struct Codecvt_14132E030;
struct State_14132E030;
int sub_000000014132E2F0(const Codecvt_14132E030* pThis, State_14132E030* pState, const char* pFirst1, const char* pLast1,
                         const char** ppMid1, char16_t* pFirst2, char16_t* pLast2, char16_t** ppMid2);   // 0x000000014132E2F0

// 0x000000014132E030
int sub_000000014132E030(const Codecvt_14132E030* pThis, State_14132E030* pState, const char* pFirst1, const char* pLast1,
                         unsigned long long nCount)
{
    const char* const pEnd1 = pLast1;
    const char* pMid1;
    char16_t* pMid2;
    char16_t chUnit;
    const char* pFirst2 = pFirst1;
    for (; 0 < nCount && pFirst2 != pEnd1;)
    {
        switch (sub_000000014132E2F0(pThis, pState, pFirst2, pEnd1, &pMid1, &chUnit, &chUnit + 1, &pMid2))
        {
        case 3:
            {
                unsigned long long nLeft = pEnd1 - pFirst2;
                pFirst2 += nCount < nLeft ? nCount : nLeft;
            }
            goto done;
        case 0:
            if (pMid2 == &chUnit + 1)
                --nCount;
            pFirst2 = pMid1;
            break;
        default:
            goto done;
        }
    }
done:
    long long nDiff = pFirst2 - pFirst1;
    return (int)(0x7FFFFFFF < nDiff ? 0x7FFFFFFF : nDiff);
}
