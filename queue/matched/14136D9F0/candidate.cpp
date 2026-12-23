// The virtual copy of a callable whose capture is a byte range: base vtable, the range copied, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FF030[];   // 0x00000001417FF030
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct RangeCallable_14136D9F0
{
    void** pVtbl;
    const void* pData;
    unsigned long long nSize;
};

// 0x000000014136D9F0
RangeCallable_14136D9F0* sub_000000014136D9F0(const RangeCallable_14136D9F0* pThis, RangeCallable_14136D9F0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_00000001417FF030;
    return pWhere;
}
