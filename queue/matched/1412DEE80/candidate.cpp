// The virtual copy of a callable whose capture is a byte range: base vtable, the range copied, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141711C50[];   // 0x0000000141711C50
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct RangeCallable_1412DEE80
{
    void** pVtbl;
    const void* pData;
    unsigned long long nSize;
};

// 0x00000001412DEE80
RangeCallable_1412DEE80* sub_00000001412DEE80(const RangeCallable_1412DEE80* pThis, RangeCallable_1412DEE80* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_0000000141711C50;
    return pWhere;
}
