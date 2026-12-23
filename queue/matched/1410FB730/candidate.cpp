// Copy-constructs the callable into pWhere: base vtable (0x141717548), the id, the body (0x1411B3370), the data
// (0x14005CDA0 from its pointer and size) and the last capture by its own copy constructor, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE000[];   // 0x00000001417BE000

struct sub_00000001411B3370_Msg;
sub_00000001411B3370_Msg* sub_00000001411B3370(sub_00000001411B3370_Msg* m, const sub_00000001411B3370_Msg* pFrom);   // 0x00000001411B3370
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Callable_1410FB730
{
    void** pVtbl;                           // 0x00
    unsigned long long nId;                 // 0x08
    char tBody[0x38];                       // 0x10
    const void* pData;                      // 0x48
    unsigned long long nSize;               // 0x50
    char _unk0x58[0x18];                    // 0x58
    Payload_1413832F0 tTail;                // 0x70
};

// 0x00000001410FB730
Callable_1410FB730* sub_00000001410FB730(const Callable_1410FB730* pThis, Callable_1410FB730* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nId = pThis->nId;
    sub_00000001411B3370((sub_00000001411B3370_Msg*)pWhere->tBody, (const sub_00000001411B3370_Msg*)pThis->tBody);
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    new (&pWhere->tTail) Payload_1413832F0(pThis->tTail);
    pWhere->pVtbl = g_00000001417BE000;
    return pWhere;
}
