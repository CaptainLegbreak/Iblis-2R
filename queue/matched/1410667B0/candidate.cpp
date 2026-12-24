struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416CFEB8[];   // 0x00000001416CFEB8

struct Bound_1410667B0
{
    Payload_1412F4B00 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_1412F4B00 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    int nValue;                             // 0x50
    char unk0x54[0x58 - 0x54];
    unsigned long long aFirst[5];           // 0x58  string: data 0x58, length 0x60
    unsigned long long aSecond[5];          // 0x80  string: data 0x80, length 0x88
    void* pTail;                            // 0xA8
};
struct Callable_1410667B0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410667B0 tBound;                 // 0x10
};

__forceinline void CopyBound_1410667B0(Bound_1410667B0* pTo, const Bound_1410667B0* pFrom)
{
    new (&pTo->tFirst) Payload_1412F4B00(pFrom->tFirst);
    new (&pTo->tSecond) Payload_1412F4B00(pFrom->tSecond);
    pTo->nValue = pFrom->nValue;
    sub_000000014005CDB0((String_1400357E0*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    sub_000000014005CDB0((String_1400357E0*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then two payloads, a value, two texts and a tail pointer.
// 0x00000001410667B0
Callable_1410667B0* sub_00000001410667B0(const Callable_1410667B0* pThis, Callable_1410667B0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410667B0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416CFEB8;
    return pWhere;
}
