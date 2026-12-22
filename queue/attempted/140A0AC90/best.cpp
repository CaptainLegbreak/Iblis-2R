#include <string.h>

struct Table_140A0AC90
{
    unsigned int nCount;                    // 0x00
    char pad4[4];
    void* pSource;                          // 0x08
    unsigned int* pValues;                  // 0x10
};
struct Context_140A0AC90
{
    char pad0[0x3C9];
    bool bHasValues;                        // 0x3C9
    char pad3CA[0x3D0 - 0x3CA];
    Table_140A0AC90* pTable;                // 0x3D0
};
int sub_0000000140A09FA0(Context_140A0AC90* pContext, int nFlags);   // 0x0000000140A09FA0
int sub_0000000140A0A850(Context_140A0AC90* pContext, void* p1, void* p2, bool bLoad);   // 0x0000000140A0A850

// Copies up to nCount values out of the context's table (zeros when it has none) and zero-fills the rest.
// 0x0000000140A0AC90
int sub_0000000140A0AC90(Context_140A0AC90* pContext, unsigned int nCount, unsigned int* pOut)
{
    if (!pContext->pTable) {
        int nResult = sub_0000000140A09FA0(pContext, 0);
        if (nResult)
            return nResult;
    }
    Table_140A0AC90* pTable = pContext->pTable;
    if (!pTable->pSource) {
        int nResult = sub_0000000140A0A850(pContext, 0, 0, true);
        if (nResult)
            return nResult;
    }
    unsigned int nAvailable = nCount > pTable->nCount ? pTable->nCount : nCount;
    unsigned int nDone = 0;
    if (pContext->bHasValues) {
        for (; nDone < nAvailable; ++nDone)
            pOut[nDone] = pTable->pValues[nDone];
    } else if (nAvailable) {
        memset(pOut, 0, (unsigned long long)nAvailable * 4);
        nDone = nAvailable;
    }
    if (nDone < nCount)
        memset(pOut + nDone, 0, (unsigned long long)(nCount - nDone) * 4);
    return 0;
}
