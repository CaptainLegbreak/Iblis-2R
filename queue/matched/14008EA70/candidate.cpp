extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718C18[];   // 0x0000000141718C18

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

__forceinline void MoveString_140035890(String_140035890* pTo, String_140035890* pFrom)
{
    pTo->nSize = 0;
    pTo->pData = pTo->aBuffer;
    pTo->nCapacity = 0xF;
    pTo->bNotOwned = 1;
    pTo->aBuffer[0] = '\0';
    char* pData = pFrom->pData;
    if (!pFrom->bNotOwned)
    {
        pTo->pData = pData;
        pTo->bNotOwned = 0;
        pTo->nSize = pFrom->nSize;
        pTo->nCapacity = pFrom->nCapacity;
        pFrom->nCapacity = 0x10;
        pFrom->bNotOwned = 1;
        return;
    }
    const unsigned long long nSize = pFrom->nSize;
    pTo->nCapacity = 0x10;
    pTo->bNotOwned = 1;
    sub_000000014005CEC0(pTo, nSize);
    if (nSize)
        memcpy(pTo->pData, pData, nSize);
    pTo->pData[nSize] = '\0';
    pTo->nSize = nSize;
}

struct Bound_14008EA70
{
    Payload_140C2D9A0 tName;                // 0x00
    char unk0x10[0x28 - 0x10];
    bool b28;                               // 0x28
    bool b29;                               // 0x29
    bool b2A;                               // 0x2A
    String_140035890 tText;                 // 0x30
    char unk0x58[0x60 - 0x58];
    int n60;                                // 0x60
    bool b64;                               // 0x64
    void* p68;                              // 0x68
    Payload_14113D830 tPayload;             // 0x70
};
struct Event14008EA70
{
    void** pVTable;                         // 0x00
    Bound_14008EA70 tBound;                 // 0x08
};

__forceinline void MoveBound_14008EA70(Bound_14008EA70* pTo, Bound_14008EA70* pFrom)
{
    new (&pTo->tName) Payload_140C2D9A0(pFrom->tName);
    pTo->b28 = pFrom->b28;
    pTo->b29 = pFrom->b29;
    pTo->b2A = pFrom->b2A;
    MoveString_140035890(&pTo->tText, &pFrom->tText);
    pTo->n60 = pFrom->n60;
    pTo->b64 = pFrom->b64;
    pTo->p68 = pFrom->p68;
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
}

// Constructor from the source: copies the name, three flags, takes over the text (copying it when the source does not own its storage), copies an int, a flag, a value and the payload, then sets the final vtable.
// 0x000000014008EA70
Event14008EA70* sub_000000014008EA70(Event14008EA70* pEvent, Bound_14008EA70* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    MoveBound_14008EA70(&pEvent->tBound, pSource);
    pEvent->pVTable = g_0000000141718C18;
    return pEvent;
}
