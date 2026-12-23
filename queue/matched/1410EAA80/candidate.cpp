struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD498[];   // 0x00000001417BD498

struct Bound_1410EAA80
{
    Payload_1413832F0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_1413832F0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    int nValue;                             // 0x50
    char unk0x54[0x58 - 0x54];
    unsigned long long aFirst[5];           // 0x58  string: data 0x58, length 0x60
    unsigned long long aSecond[5];          // 0x80  string: data 0x80, length 0x88
    void* pTail;                            // 0xA8
};
struct Callable_1410EAA80
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410EAA80 tBound;                 // 0x10
};

__forceinline void CopyBound_1410EAA80(Bound_1410EAA80* pTo, const Bound_1410EAA80* pFrom)
{
    new (&pTo->tFirst) Payload_1413832F0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_1413832F0(pFrom->tSecond);
    pTo->nValue = pFrom->nValue;
    sub_000000014005CDA0((String_140035890*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    sub_000000014005CDA0((String_140035890*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then two payloads, a value, two texts and a tail pointer.
// 0x00000001410EAA80
Callable_1410EAA80* sub_00000001410EAA80(const Callable_1410EAA80* pThis, Callable_1410EAA80* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410EAA80(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BD498;
    return pWhere;
}
