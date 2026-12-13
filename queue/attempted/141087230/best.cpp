struct Source_141087230
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Range_141087230
{
    int* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_0000000141089940(void* p1, Source_141087230* pSource, void* p3, void* p4, Range_141087230* pFirst, Range_141087230* pSecond, int nFlags, void* pDropped, void* pExtra);   // 0x0000000141089940
// 0x0000000141087230
void* sub_0000000141087230(void* p1, Source_141087230* pSource, void* p3, void* p4, int nFlags, void* pExtra)
{
    int nResult = 0;
    Range_141087230 tFirst;
    tFirst.pResult = &nResult;
    tFirst.nCount = pSource->nCount;
    tFirst.nStart = 0;
    Range_141087230 tSecond;
    tSecond.pResult = &nResult;
    tSecond.nCount = pSource->nCount;
    tSecond.nStart = 0;
    return sub_0000000141089940(p1, pSource, p3, p4, &tFirst, &tSecond, nFlags, 0, pExtra);
}
