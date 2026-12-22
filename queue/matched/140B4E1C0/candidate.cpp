#include <string.h>

struct View_140B3E480;

struct ViewVtbl_140B4E1C0
{
    void* pfnSlot0;                                                                                         // 0x00
    bool (*pfnPair)(View_140B3E480* pView, const char* pKey, const char* pKeyEnd, const char* pValue, const char* pValueEnd); // 0x08
    bool (*pfnFinish)(View_140B3E480* pView);                                                               // 0x10
};

struct View_140B3E480
{
    const void* pVtbl;                      // 0x00
    void* pTarget;                          // 0x08
};

static inline bool IsSpace_140B4E1C0(char c)
{
    return c == ' ' || (unsigned char)(c - 9) <= 4;
}

// 0x0000000140B4E1C0
bool sub_0000000140B4E1C0(View_140B3E480* pView, void* pData, int nSize)
{
    const char* p = (const char*)pData;
    const char* pEnd = p + (unsigned int)nSize;
    while (p < pEnd)
    {
        const char* pLine = (const char*)memchr(p, '\n', pEnd - p);
        if (!pLine)
            pLine = pEnd;
        if (p == pLine)
        {
            ++p;
            continue;
        }
        while (p < pLine && IsSpace_140B4E1C0(*p))
            ++p;
        const char* pKey = p;
        p = pLine + 1;
        if (*pKey == '#')
            continue;
        const char* pValueEnd = pLine;
        while (pValueEnd > pKey && IsSpace_140B4E1C0(pValueEnd[-1]))
            --pValueEnd;
        const char* pKeyEnd = pKey + 1;
        while (pKeyEnd < pValueEnd && !IsSpace_140B4E1C0(*pKeyEnd) && *pKeyEnd != '=')
            ++pKeyEnd;
        const char* pValue = pKeyEnd + 1;
        while (pValue < pValueEnd && (IsSpace_140B4E1C0(*pValue) || *pValue == '='))
            ++pValue;
        if (pKeyEnd > pKey && pValueEnd > pValue)
        {
            if (!((const ViewVtbl_140B4E1C0*)pView->pVtbl)->pfnPair(pView, pKey, pKeyEnd, pValue, pValueEnd))
                return false;
        }
    }
    return ((const ViewVtbl_140B4E1C0*)pView->pVtbl)->pfnFinish(pView);
}
