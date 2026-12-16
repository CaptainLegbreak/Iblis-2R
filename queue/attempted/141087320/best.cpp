struct Source_141087320
{
    void* pData;
    int nCount;
};

struct Range_141087320
{
    char* pResult;
    int nCount;
    int nStart;
};

void* sub_000000014108A370(void* p1, Source_141087320* pSource, void* p3, void* p4, Range_141087320* pFirst, Range_141087320* pSecond, int nFlags, void* pDropped, void* pExtra);   // 0x000000014108A370

// 0x0000000141087320
void* sub_0000000141087320(void* p1, Source_141087320* pSource, void* p3, void* p4, int nFlags, void* pExtra)
{
    char aResult[8] = {};
    Range_141087320 tFirst;
    tFirst.pResult = aResult;
    tFirst.nCount = pSource->nCount;
    tFirst.nStart = 0;
    Range_141087320 tSecond;
    tSecond.pResult = aResult;
    tSecond.nCount = pSource->nCount;
    tSecond.nStart = 0;
    return sub_000000014108A370(p1, pSource, p3, p4, &tFirst, &tSecond, nFlags, 0, pExtra);
}
