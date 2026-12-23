struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD7A0[];   // 0x00000001417BD7A0

struct Bound_1410F54E0
{
    unsigned long long aFirst[5];           // 0x00  string: data 0x00, length 0x08
    unsigned long long aSecond[5];          // 0x28  string: data 0x28, length 0x30
    unsigned long long n50;                 // 0x50
    unsigned long long n58;                 // 0x58
    int n60;                                // 0x60
    int n64;                                // 0x64
    Payload_14113D830 tPayload;             // 0x68
};
struct Source_1410F54E0
{
    unsigned long long nId;                 // 0x00
    Bound_1410F54E0 tBound;                 // 0x08
};
struct Event_1410F54E0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410F54E0 tBound;                       // 0x10
};

__forceinline void CopyBound_1410F54E0(Bound_1410F54E0* pTo, const Bound_1410F54E0* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    sub_000000014005CDA0((String_140035890*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    pTo->n50 = pFrom->n50;
    pTo->n58 = pFrom->n58;
    pTo->n60 = pFrom->n60;
    pTo->n64 = pFrom->n64;
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
}

// Constructor from the source: copies the id, two texts, four values and the payload, then sets the final vtable.
// 0x00000001410F54E0
Event_1410F54E0* sub_00000001410F54E0(Event_1410F54E0* pEvent, const Source_1410F54E0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410F54E0(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BD7A0;
    return pEvent;
}
