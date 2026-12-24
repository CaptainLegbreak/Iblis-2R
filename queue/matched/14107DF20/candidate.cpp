// Forwards a call to a stored callback: copies the caller's span of 0x28-byte records into a fresh list and hands the
// callback its context, the key, the caller's argument, the list and the binding's stored value.

struct Record_14107DF20
{
    char aData[0x28];
};

struct Span_14107DF20
{
    Record_14107DF20* pData;   // 0x00
    long long nCount;          // 0x08
};

struct List_14107DF20
{
    Record_14107DF20* pBegin;   // 0x00
    Record_14107DF20* pEnd;     // 0x08
    Record_14107DF20* pLast;    // 0x10
    List_14107DF20() { pLast = nullptr; pBegin = nullptr; pEnd = nullptr; }
};

void sub_0000000140611F10(List_14107DF20* pList, Record_14107DF20* pFirst, Record_14107DF20* pLast);   // 0x0000000140611F10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

typedef void (*Callback_14107DF20)(void* pContext, int nKey, void* pArg, List_14107DF20* pList, int nValue);

struct Binding_14107DF20
{
    char pad00[0x08];
    Callback_14107DF20 pfnCallback;   // 0x08
    int nValue;                       // 0x10
    char pad14[0x0C];
    void* pContext;                   // 0x20
};

// 0x000000014107DF20
void sub_000000014107DF20(Binding_14107DF20* pBinding, int* pKey, void* pArg, Span_14107DF20* pSpan)
{
    void* pContext = pBinding->pContext;
    Callback_14107DF20 pfnCallback = pBinding->pfnCallback;
    int nValue = pBinding->nValue;
    List_14107DF20 tList;
    sub_0000000140611F10(&tList, pSpan->pData, pSpan->pData + pSpan->nCount);
    pfnCallback(pContext, *pKey, pArg, &tList, nValue);
}
