struct Search_1401D53E0
{
    void* pFound;       // 0x00
    int nIndex;         // 0x08
    void* pFallback;    // 0x10
    int nKeyA;          // 0x18
    int nKeyB;          // 0x1C
    int nCount;         // 0x20
};

int sub_00000001401B8EC0(void* pItem, Search_1401D53E0* pSearch);   // 0x00000001401B8EC0
// iblis: differs the walker hands the visitor this search record as its context, typed here for the call site
void sub_00000001401B82C0(void* pRoot, int nA, int nB, int nMode, int nTag, int (*pfnVisit)(void*, Search_1401D53E0*), Search_1401D53E0* pSearch, int nFlags);   // 0x00000001401B82C0

// Walks the root with the 0x1401B8EC0 visitor looking for key nKey; returns the exact hit, or else the fallback.
// 0x00000001401D53E0
void* sub_00000001401D53E0(void* pRoot, int nKey)
{
    Search_1401D53E0 tSearch;
    tSearch.pFound = nullptr;
    tSearch.nIndex = -1;
    tSearch.pFallback = nullptr;
    tSearch.nKeyA = nKey;
    tSearch.nKeyB = nKey;
    tSearch.nCount = 0;
    sub_00000001401B82C0(pRoot, 0, 0, 3, 0xA283, sub_00000001401B8EC0, &tSearch, 0);
    return !tSearch.pFound ? tSearch.pFallback : tSearch.pFound;
}
