struct Object_140D86440
{
    char pad00[8];
    int nCount;                             // 0x08
};

#pragma pack(push, 4)
struct Info_140D86440
{
    char pad00[0xC];
    long long nPending;                     // 0x0C
};
#pragma pack(pop)

void sub_0000000140D864B0(Object_140D86440* pObject, void* pArg2, int nIndex, void* pArg4, int nArg5, void* pArg6, void* pArg7, Info_140D86440* pInfo);   // 0x0000000140D864B0
void sub_0000000140D86620(Object_140D86440* pObject, void* pArg2, int nIndex, Info_140D86440* pInfo);   // 0x0000000140D86620

// Runs the step at 0x140D864B0 for a valid index (0 to the count, with a non-empty object), then the follow-up at
// 0x140D86620 when the info has something pending. The callee never reads its seventh argument and LTCG dropped it (no setup in the original), so none is passed.
// 0x0000000140D86440
void sub_0000000140D86440(Object_140D86440* pObject, void* pArg2, int nIndex, void* pArg4, int nArg5, void* pArg6,
    void* pArg7, Info_140D86440* pInfo)
{
    if (pObject->nCount > 0 && nIndex >= 0 && nIndex <= pObject->nCount)
    {
        sub_0000000140D864B0(pObject, pArg2, nIndex, pArg4, nArg5, pArg6, nullptr, pInfo);
        if (pInfo->nPending)
            sub_0000000140D86620(pObject, nullptr, nIndex, pInfo);
    }
}
