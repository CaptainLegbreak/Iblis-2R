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
extern void* g_00000001416CFEF0[];   // 0x00000001416CFEF0

struct Callable_1410668A0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    void* pOwner;                           // 0x10
    Payload_1412F4B00 tPayload;             // 0x18
    char unk0x28[0x40 - 0x28];
    int nValue;                             // 0x40
    char unk0x44[0x48 - 0x44];
    unsigned long long aFirst[5];           // 0x48  string: data 0x48, length 0x50
    unsigned long long aSecond[5];          // 0x70  string: data 0x70, length 0x78
    unsigned long long nTail;               // 0x98
};

// Copies the callable into pWhere: two pointers, the payload, a value, two texts and a tail value.
// 0x00000001410668A0
Callable_1410668A0* sub_00000001410668A0(const Callable_1410668A0* pThis, Callable_1410668A0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    pWhere->pOwner = pThis->pOwner;
    new (&pWhere->tPayload) Payload_1412F4B00(pThis->tPayload);
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDB0((String_1400357E0*)pWhere->aFirst, (const char*)((const void*)pThis->aFirst[0]), pThis->aFirst[1]);
    sub_000000014005CDB0((String_1400357E0*)pWhere->aSecond, (const char*)((const void*)pThis->aSecond[0]), pThis->aSecond[1]);
    pWhere->nTail = pThis->nTail;
    pWhere->pVtbl = g_00000001416CFEF0;
    return pWhere;
}
