struct Search_140193010
{
    void* pFound;       // 0x00
    int nIndex;         // 0x08
    void* pFallback;    // 0x10
    int nKeyA;          // 0x18
    int nKeyB;          // 0x1C
    int nCount;         // 0x20
};

int sub_00000001401819F0(void* pItem, Search_140193010* pSearch);   // 0x00000001401819F0
// iblis: differs the walker hands the visitor this search record as its context, typed here for the call site
void sub_0000000140181660(void* pRoot, int nA, int nB, int nMode, int nTag, int (*pfnVisit)(void*, Search_140193010*), Search_140193010* pSearch, int nFlags);   // 0x0000000140181660

// Walks the root with the 0x1401819F0 visitor looking for key nKey; returns the exact hit, or else the fallback.
// 0x0000000140193010
void* sub_0000000140193010(void* pRoot, int nKey)
{
    Search_140193010 tSearch;
    tSearch.pFound = nullptr;
    tSearch.nIndex = -1;
    tSearch.pFallback = nullptr;
    tSearch.nKeyA = nKey;
    tSearch.nKeyB = nKey;
    tSearch.nCount = 0;
    sub_0000000140181660(pRoot, 0, 0, 3, 0xA283, sub_00000001401819F0, &tSearch, 0);
    return !tSearch.pFound ? tSearch.pFallback : tSearch.pFound;
}
