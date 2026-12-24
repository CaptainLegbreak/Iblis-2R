// 0x0000000140C052A0  forwards a call to a stored callback: copies the caller's span of 0x28-byte records into a
// fresh list and hands the callback its context, the key, the caller's argument and the list.

struct String_1400357E0
{
    char aData[0x28];
};

struct Span_140C052A0
{
    String_1400357E0* pData;   // 0x00
    long long nCount;          // 0x08
};

struct Array_6818C0
{
    String_1400357E0* pBegin;   // 0x00
    String_1400357E0* pEnd;     // 0x08
    String_1400357E0* pLast;    // 0x10
    Array_6818C0() { pLast = nullptr; pBegin = nullptr; pEnd = nullptr; }
};

void sub_0000000140611F10(Array_6818C0* p,const String_1400357E0* begin,const String_1400357E0* end);   // 0x0000000140611F10

typedef void (*Callback_140C052A0)(void* pContext, int nKey, void* pArg, Array_6818C0* pList);

struct Binding_140C052A0
{
    char pad00[0x08];
    Callback_140C052A0 pfnCallback;   // 0x08
    char pad10[0x08];
    void* pContext;                   // 0x18
};

// 0x0000000140C052A0
void sub_0000000140C052A0(Binding_140C052A0* pBinding, int* pKey, void* pArg, Span_140C052A0* pSpan)
{
    void* pContext = pBinding->pContext;
    Callback_140C052A0 pfnCallback = pBinding->pfnCallback;
    Array_6818C0 tList;
    sub_0000000140611F10(&tList, (const String_1400357E0*)pSpan->pData, (const String_1400357E0*)(pSpan->pData + pSpan->nCount));
    pfnCallback(pContext, *pKey, pArg, &tList);
}
