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
extern void* g_00000001417BD500[];   // 0x00000001417BD500

struct Callable_1410EAB70
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    void* pOwner;                           // 0x10
    Payload_1413832F0 tPayload;             // 0x18
    char unk0x28[0x40 - 0x28];
    int nValue;                             // 0x40
    char unk0x44[0x48 - 0x44];
    unsigned long long aFirst[5];           // 0x48  string: data 0x48, length 0x50
    unsigned long long aSecond[5];          // 0x70  string: data 0x70, length 0x78
    unsigned long long nTail;               // 0x98
};

// Copies the callable into pWhere: two pointers, the payload, a value, two texts and a tail value.
// 0x00000001410EAB70
Callable_1410EAB70* sub_00000001410EAB70(const Callable_1410EAB70* pThis, Callable_1410EAB70* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->pOwner = pThis->pOwner;
    new (&pWhere->tPayload) Payload_1413832F0(pThis->tPayload);
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDA0((String_140035890*)pWhere->aFirst, (const char*)((const void*)pThis->aFirst[0]), pThis->aFirst[1]);
    sub_000000014005CDA0((String_140035890*)pWhere->aSecond, (const char*)((const void*)pThis->aSecond[0]), pThis->aSecond[1]);
    pWhere->nTail = pThis->nTail;
    pWhere->pVtbl = g_00000001417BD500;
    return pWhere;
}
