#include <xlocinfo.h>
#include <cstring>

struct Codecvt_14132BFD0
{
    void* pVtbl;                    // 0x00
    unsigned long long nRefs;       // 0x08
    _Cvtvec tCvt;                   // 0x10
};

// Writes the shift sequence that returns the state to the initial one into [pFirst, pLast), as codecvt's unshift:
// 0 ok, 1 partial (no room; the state is restored), 2 error.
// 0x000000014132BFD0
int sub_000000014132BFD0(Codecvt_14132BFD0* pThis, mbstate_t* pState, char* pFirst, char* pLast, char** ppMid)
{
    *ppMid = pFirst;
    char aBuffer[5];
    mbstate_t tOld = *pState;
    int nBytes = _Wcrtomb(aBuffer, L'\0', pState, &pThis->tCvt);
    if (nBytes <= 0)
        return 2;
    --nBytes;
    if (pLast - *ppMid < nBytes)
    {
        *pState = tOld;
        return 1;
    }
    if (nBytes > 0)
    {
        memcpy(*ppMid, aBuffer, nBytes);
        *ppMid += nBytes;
    }
    return 0;
}
