// 0x00000001410FB520  forwards a call to a stored callback: copies the caller's span of 0x28-byte records into a
// fresh list and hands the callback the key and the list.

struct Record_1410FB520
{
    char aData[0x28];
};

struct Span_1410FB520
{
    Record_1410FB520* pData;   // 0x00
    long long nCount;          // 0x08
};

struct List_1410FB520
{
    Record_1410FB520* pBegin;   // 0x00
    Record_1410FB520* pEnd;     // 0x08
    Record_1410FB520* pLast;    // 0x10
    List_1410FB520() { pLast = nullptr; pBegin = nullptr; pEnd = nullptr; }
};

void sub_00000001406818C0(List_1410FB520* pList, Record_1410FB520* pFirst, Record_1410FB520* pLast);   // 0x00000001406818C0
// iblis: differs this unit's own view of the types; same registers and sizes

// The stored callback, an object of its own; it does not read its third parameter.
struct Callback_1410FB520
{
    void* pUnknown00;          // 0x00
    void* pWeak;               // 0x08
};

void sub_00000001410FB060(Callback_1410FB520* pCallback, int nKey, void* pUnused, List_1410FB520* pList);   // 0x00000001410FB060

struct Binding_1410FB520
{
    char pad00[0x08];
    Callback_1410FB520 tCallback;   // 0x08
};

// 0x00000001410FB520
void sub_00000001410FB520(Binding_1410FB520* pBinding, int* pKey, void* pUnused, Span_1410FB520* pSpan)
{
    List_1410FB520 tList;
    sub_00000001406818C0(&tList, pSpan->pData, pSpan->pData + pSpan->nCount);
    // non-original: the link dropped the third argument, so what the source passed there is not known.
    sub_00000001410FB060(&pBinding->tCallback, *pKey, nullptr, &tList);
}
