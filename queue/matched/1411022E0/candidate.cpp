// Forwards a call to a stored callback: copies the caller's span of 0x28-byte records into a fresh list and hands the
// callback its context, the key, the caller's argument, the list and the binding's stored value.

struct Record_1411022E0
{
    char aData[0x28];
};

struct Span_1411022E0
{
    Record_1411022E0* pData;   // 0x00
    long long nCount;          // 0x08
};

struct List_1411022E0
{
    Record_1411022E0* pBegin;   // 0x00
    Record_1411022E0* pEnd;     // 0x08
    Record_1411022E0* pLast;    // 0x10
    List_1411022E0() { pLast = nullptr; pBegin = nullptr; pEnd = nullptr; }
};

void sub_00000001406818C0(List_1411022E0* pList, Record_1411022E0* pFirst, Record_1411022E0* pLast);   // 0x00000001406818C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

typedef void (*Callback_1411022E0)(void* pContext, int nKey, void* pArg, List_1411022E0* pList, int nValue);

struct Binding_1411022E0
{
    char pad00[0x08];
    Callback_1411022E0 pfnCallback;   // 0x08
    int nValue;                       // 0x10
    char pad14[0x0C];
    void* pContext;                   // 0x20
};

// 0x00000001411022E0
void sub_00000001411022E0(Binding_1411022E0* pBinding, int* pKey, void* pArg, Span_1411022E0* pSpan)
{
    void* pContext = pBinding->pContext;
    Callback_1411022E0 pfnCallback = pBinding->pfnCallback;
    int nValue = pBinding->nValue;
    List_1411022E0 tList;
    sub_00000001406818C0(&tList, pSpan->pData, pSpan->pData + pSpan->nCount);
    pfnCallback(pContext, *pKey, pArg, &tList, nValue);
}
