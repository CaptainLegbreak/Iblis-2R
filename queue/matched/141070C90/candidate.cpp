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
extern void* g_00000001416D03F0[];   // 0x00000001416D03F0

struct Bound_141070C90
{
    unsigned long long aFirst[5];           // 0x00  string: data 0x00, length 0x08
    unsigned long long aSecond[5];          // 0x28  string: data 0x28, length 0x30
    unsigned long long n50;                 // 0x50
    unsigned long long n58;                 // 0x58
    int n60;                                // 0x60
    int n64;                                // 0x64
    Payload_1412F4B00 tPayload;             // 0x68
};
struct Event_141070C90
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141070C90 tBound;                       // 0x10
};

__forceinline void CopyBound_141070C90(Bound_141070C90* pTo, const Bound_141070C90* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    sub_000000014005CDB0((String_1400357E0*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    pTo->n50 = pFrom->n50;
    pTo->n58 = pFrom->n58;
    pTo->n60 = pFrom->n60;
    pTo->n64 = pFrom->n64;
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
}

// Copies the callable into pWhere: the id, two texts, four values and the payload.
// 0x0000000141070C90
Event_141070C90* sub_0000000141070C90(const Event_141070C90* pThis, Event_141070C90* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    CopyBound_141070C90(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416D03F0;
    return pWhere;
}
