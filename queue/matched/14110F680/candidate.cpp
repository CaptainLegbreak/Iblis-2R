extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390
extern void* g_00000001417BF0E8[];   // 0x00000001417BF0E8

struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_14110F680
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_14110F680(const String_14110F680& tOther)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), tOther.pData, tOther.nSize);
    }
};

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct Message_00000001411765B0
{
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0

    void** pVtbl;                           // 0x00
    void* internal_metadata;                     // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                                // 0x18
    int f_1c;                                // 0x1C
    int f_20;                                // 0x20
};


struct Message_000000014119D330
{
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330

    void** pVtable;                         // 0x00
    void* internal_metadata;                // 0x08
    void* p10;                              // 0x10
    void* f_18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14110F680
{
    unsigned long long nId;                 // 0x00
    Message_00000001411765B0 tObject;              // 0x08
    Message_000000014119D330 tValue;                 // 0x30
    String_14110F680 tName;                 // 0x58
    Payload_14113D830 tPayload;             // 0x80
};
struct Event14110F680
{
    void** pVTable;                         // 0x00
    Bound_14110F680 tBound;                 // 0x08
};

__forceinline void CopyBound_14110F680(Bound_14110F680* pTo, const Bound_14110F680* pFrom)
{
    pTo->nId = pFrom->nId;
    Message_00000001411765B0* pMessage = &pTo->tObject;
    pMessage->pVtbl = g_00000001417CBF80;
    pMessage->internal_metadata = nullptr;
    pMessage->nCachedSize = 0;
    pMessage->f_18 = 0;
    pMessage->f_1c = 0;
    pMessage->f_20 = 0;
    memset(pMessage->has_bits, 0, sizeof(pMessage->has_bits));
    pMessage->MergeFrom(pFrom->tObject);
    Message_000000014119D330* pValue = &pTo->tValue;
    pValue->internal_metadata = nullptr;
    pValue->pVtable = (void**)((const char*)g_00000001417CE390);
    _ReadWriteBarrier();
    pValue->p10 = nullptr;
    pValue->f_18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(pFrom->tValue);
    new (&pTo->tName) String_14110F680(pFrom->tName);
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the message, the held value, the name and the payload, then sets the final vtable.
// 0x000000014110F680
Event14110F680* sub_000000014110F680(Event14110F680* pEvent, const Bound_14110F680* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14110F680(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BF0E8;
    return pEvent;
}


