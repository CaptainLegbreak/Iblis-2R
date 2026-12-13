extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417E2220[];   // 0x00000001417E2220
extern void* g_00000001417BDCD8[];   // 0x00000001417BDCD8

struct Message_141175800
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18

    void MergeFrom(const Message_141175800* pFrom);   // 0x0000000141175800
};

struct Value_14122E490
{
    void Assign(const Value_14122E490* pOther);   // 0x000000014122E490

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

struct Bound_1410F9D70
{
    Message_141175800 tMessage;             // 0x00
    Value_14122E490 tValue;                 // 0x20
    unsigned long long nCount;              // 0x40
};
struct Event_1410F9D70
{
    void** pVTable;                         // 0x00
    Bound_1410F9D70 tBound;                       // 0x08
};

__forceinline void CopyBound_1410F9D70(Bound_1410F9D70* pTo, const Bound_1410F9D70* pFrom)
{
    Message_141175800* pMessage = &pTo->tMessage;
    pMessage->pVtbl = g_00000001417CBD98;
    pMessage->pMetadata = nullptr;
    pMessage->nCachedSize = 0;
    pMessage->n18 = 0;
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->MergeFrom(&pFrom->tMessage);
    Value_14122E490* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E2220;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->Assign(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nCount;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nCount);
}

// Constructor from the bound values: copies the message, the held value and the count, then sets the final vtable.
// 0x00000001410F9D70
Event_1410F9D70* sub_00000001410F9D70(Event_1410F9D70* pEvent, const Bound_1410F9D70* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_1410F9D70(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BDCD8;
    return pEvent;
}
