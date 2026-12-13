// Move constructor of the wide string: steals a heap buffer, or copies an inline one through 0x140A2CBF0; leaves the source empty and inline.
struct WString_140BC1610;
void sub_0000000140A2CBF0(WString_140BC1610* pThis, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0

struct WString_140BC1610
{
    wchar_t* pData;                         // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    wchar_t aInline[8];                     // 0x18
};

// 0x0000000140BC1610
WString_140BC1610* sub_0000000140BC1610(WString_140BC1610* pThis, WString_140BC1610* pOther)
{
    if (!pOther->bInline)
    {
        pThis->pData = pOther->pData;
        pThis->bInline = 0;
        pThis->nLength = pOther->nLength;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = pOther->aInline;
        pOther->nLength = 0;
        pOther->nCapacity = 15;
        pOther->bInline = 1;
        pOther->aInline[0] = 0;
    }
    else
    {
        sub_0000000140A2CBF0(pThis, pOther->pData, pOther->nLength);
    }
    return pThis;
}
