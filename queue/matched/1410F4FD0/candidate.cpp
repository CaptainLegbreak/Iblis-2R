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
extern void* g_00000001417BD7A0[];   // 0x00000001417BD7A0

struct Bound_1410F4FD0
{
    unsigned long long aFirst[5];           // 0x00  string: data 0x00, length 0x08
    unsigned long long aSecond[5];          // 0x28  string: data 0x28, length 0x30
    unsigned long long n50;                 // 0x50
    unsigned long long n58;                 // 0x58
    int n60;                                // 0x60
    int n64;                                // 0x64
    Payload_1413832F0 tPayload;             // 0x68
};
struct Event_1410F4FD0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410F4FD0 tBound;                       // 0x10
};

__forceinline void CopyBound_1410F4FD0(Bound_1410F4FD0* pTo, const Bound_1410F4FD0* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    sub_000000014005CDA0((String_140035890*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    pTo->n50 = pFrom->n50;
    pTo->n58 = pFrom->n58;
    pTo->n60 = pFrom->n60;
    pTo->n64 = pFrom->n64;
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
}

// Copies the callable into pWhere: the id, two texts, four values and the payload.
// 0x00000001410F4FD0
Event_1410F4FD0* sub_00000001410F4FD0(const Event_1410F4FD0* pThis, Event_1410F4FD0* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    pWhere->nId = pThis->nId;
    CopyBound_1410F4FD0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BD7A0;
    return pWhere;
}
