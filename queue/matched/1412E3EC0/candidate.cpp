extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_0000000141711E98[];   // 0x0000000141711E98
// The derived inner vtable is folded with the base one in retail.
extern const char g_0000000141711E98_Derived[];   // 0x0000000141711E98
extern void* g_0000000141712100[];   // 0x0000000141712100

struct String_14137A520
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18
};

struct Inner_14137A520
{
    void** pVtbl;                           // 0x00
    String_14137A520 tText;                 // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38

    void MergeFrom(const Inner_14137A520* pFrom);   // 0x000000014137A520
};

struct Source_1412E3EC0
{
    void* pContext;                         // 0x00
    void* pOwner;                           // 0x08
    Inner_14137A520 tInner;                 // 0x10
};
struct Event_1412E3EC0
{
    void** pVTable;                         // 0x00
    void* pContext;                         // 0x08
    void* pOwner;                           // 0x10
    Inner_14137A520 tInner;                 // 0x18
};

// Copy-constructs the inner value: base vtable, empty text, then the derived vtable.
__forceinline void CopyInner_1412E3EC0(Inner_14137A520* pTo, const Inner_14137A520* pFrom)
{
    pTo->pVtbl = (void**)g_0000000141711E98;
    pTo->tText.pData = pTo->tText.szBuffer;
    pTo->tText.nSize = 0;
    pTo->tText.nCapacity = 0x800000000000000fULL;
    pTo->tText.pData[0] = 0;
    pTo->p30 = nullptr;
    pTo->p38 = nullptr;
    pTo->MergeFrom(pFrom);
    pTo->pVtbl = (void**)g_0000000141711E98_Derived;
}

// Constructor from the source: copies two pointers and the inner value, then sets the final vtable.
// 0x00000001412E3EC0
Event_1412E3EC0* sub_00000001412E3EC0(Event_1412E3EC0* pEvent, const Source_1412E3EC0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->pContext = pSource->pContext;
    pEvent->pOwner = pSource->pOwner;
    CopyInner_1412E3EC0(&pEvent->tInner, &pSource->tInner);
    pEvent->pVTable = g_0000000141712100;
    return pEvent;
}
