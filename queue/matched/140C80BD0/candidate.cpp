// 0x0000000140C80BD0  forwards a call to a stored callback: copies the caller's span of 0x28-byte records into a
// fresh list and hands the callback its context, the key, the caller's argument and the list.

struct String_140035890
{
    char aData[0x28];
};

struct Span_140C80BD0
{
    String_140035890* pData;   // 0x00
    long long nCount;          // 0x08
};

struct Array_6818C0
{
    String_140035890* pBegin;   // 0x00
    String_140035890* pEnd;     // 0x08
    String_140035890* pLast;    // 0x10
    Array_6818C0() { pLast = nullptr; pBegin = nullptr; pEnd = nullptr; }
};

void sub_00000001406818C0(Array_6818C0* p,const String_140035890* begin,const String_140035890* end);   // 0x00000001406818C0

typedef void (*Callback_140C80BD0)(void* pContext, int nKey, void* pArg, Array_6818C0* pList);

struct Binding_140C80BD0
{
    char pad00[0x08];
    Callback_140C80BD0 pfnCallback;   // 0x08
    char pad10[0x08];
    void* pContext;                   // 0x18
};

// 0x0000000140C80BD0
void sub_0000000140C80BD0(Binding_140C80BD0* pBinding, int* pKey, void* pArg, Span_140C80BD0* pSpan)
{
    void* pContext = pBinding->pContext;
    Callback_140C80BD0 pfnCallback = pBinding->pfnCallback;
    Array_6818C0 tList;
    sub_00000001406818C0(&tList, (const String_140035890*)pSpan->pData, (const String_140035890*)(pSpan->pData + pSpan->nCount));
    pfnCallback(pContext, *pKey, pArg, &tList);
}
