extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417FF078[];   // 0x00000001417FF078
// The derived inner vtable is folded with the base one in retail.
extern const char g_00000001417FF078_Derived[];   // 0x00000001417FF078
extern void* g_00000001417FF410[];   // 0x00000001417FF410

struct String_141409340
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18
};

struct Inner_141409340
{
    void** pVtbl;                           // 0x00
    String_141409340 tText;                 // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38

    void MergeFrom(const Inner_141409340* pFrom);   // 0x0000000141409340
};

struct Source_141372B90
{
    void* pContext;                         // 0x00
    void* pOwner;                           // 0x08
    Inner_141409340 tInner;                 // 0x10
};
struct Event_141372B90
{
    void** pVTable;                         // 0x00
    void* pContext;                         // 0x08
    void* pOwner;                           // 0x10
    Inner_141409340 tInner;                 // 0x18
};

// Copy-constructs the inner value: base vtable, empty text, then the derived vtable.
__forceinline void CopyInner_141372B90(Inner_141409340* pTo, const Inner_141409340* pFrom)
{
    pTo->pVtbl = (void**)g_00000001417FF078;
    pTo->tText.pData = pTo->tText.szBuffer;
    pTo->tText.nSize = 0;
    pTo->tText.nCapacity = 0x800000000000000fULL;
    pTo->tText.pData[0] = 0;
    pTo->p30 = nullptr;
    pTo->p38 = nullptr;
    pTo->MergeFrom(pFrom);
    pTo->pVtbl = (void**)g_00000001417FF078_Derived;
}

// Constructor from the source: copies two pointers and the inner value, then sets the final vtable.
// 0x0000000141372B90
Event_141372B90* sub_0000000141372B90(Event_141372B90* pEvent, const Source_141372B90* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->pContext = pSource->pContext;
    pEvent->pOwner = pSource->pOwner;
    CopyInner_141372B90(&pEvent->tInner, &pSource->tInner);
    pEvent->pVTable = g_00000001417FF410;
    return pEvent;
}
