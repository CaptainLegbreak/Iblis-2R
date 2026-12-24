// 0x0000000141077080  forwards a call to a stored callback: copies the caller's span of 0x28-byte records into a
// fresh list and hands the callback the key and the list.

struct Record_141077080
{
    char aData[0x28];
};

struct Span_141077080
{
    Record_141077080* pData;   // 0x00
    long long nCount;          // 0x08
};

struct List_141077080
{
    Record_141077080* pBegin;   // 0x00
    Record_141077080* pEnd;     // 0x08
    Record_141077080* pLast;    // 0x10
    List_141077080() { pLast = nullptr; pBegin = nullptr; pEnd = nullptr; }
};

void sub_0000000140611F10(List_141077080* pList, Record_141077080* pFirst, Record_141077080* pLast);   // 0x0000000140611F10
// iblis: differs this unit's own view of the types; same registers and sizes

// The stored callback, an object of its own; it does not read its third parameter.
struct Callback_141077080
{
    void* pUnknown00;          // 0x00
    void* pWeak;               // 0x08
};

void sub_0000000141076CC0(Callback_141077080* pCallback, int nKey, void* pUnused, List_141077080* pList);   // 0x0000000141076CC0

struct Binding_141077080
{
    char pad00[0x08];
    Callback_141077080 tCallback;   // 0x08
};

// 0x0000000141077080
void sub_0000000141077080(Binding_141077080* pBinding, int* pKey, void* pUnused, Span_141077080* pSpan)
{
    List_141077080 tList;
    sub_0000000140611F10(&tList, pSpan->pData, pSpan->pData + pSpan->nCount);
    // non-original: the link dropped the third argument, so what the source passed there is not known.
    sub_0000000141076CC0(&pBinding->tCallback, *pKey, nullptr, &tList);
}
