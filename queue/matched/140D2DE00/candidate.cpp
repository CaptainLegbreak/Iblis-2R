struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct TextRef_14008DF30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Result_14008DF30;
Result_14008DF30* sub_000000014008DF30(Result_14008DF30* pOut, const TextRef_14008DF30* pRef);   // 0x000000014008DF30

// An optional text: the text (0x28 bytes) and whether it is there.
struct OptionalText_140D2DE00
{
    char aText[0x28];                       // 0x00
    bool bHasValue;                         // 0x28
};

struct Source_140D2DE00
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void* GetTarget();              // 0x58

    char a008[0x48];
    bool bEnabled;                          // 0x050
    char a051[0x11B];
    int nKind;                              // 0x16C
    OptionalText_140D2DE00 tText;           // 0x170
};

extern const char g_000000014179D550[];   // 0x000000014179D550

// The event: its target, kind and optional text.
struct Event_140D2DE00
{
    const void* pVtbl;                      // 0x00
    void* pTarget;                          // 0x08
    int nKind;                              // 0x10
    char a14[4];
    OptionalText_140D2DE00 tText;           // 0x18

    Event_140D2DE00(Source_140D2DE00* pSource)
    {
        pTarget = pSource->GetTarget();
        pVtbl = g_000000014179D550;
        tText.bHasValue = false;
        nKind = pSource->nKind;
        if (pSource->tText.bHasValue)
            sub_000000014008DF30(reinterpret_cast<Result_14008DF30*>(tText.aText), reinterpret_cast<const TextRef_14008DF30*>(pSource->tText.aText));
    }
};

extern const char g_00000001417320F0[];   // 0x00000001417320F0
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the event in place.
struct RefCountObj_140D2DE00
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Event_140D2DE00 tObject; };   // 0x10

    RefCountObj_140D2DE00(Source_140D2DE00* pSource)
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Event_140D2DE00::Event_140D2DE00(pSource);
    }
};

// An optional shared pointer to the event.
struct OptionalEvent_140D2DE00
{
    Event_140D2DE00* pObject;
    RefCountObj_140D2DE00* pRep;
    bool bHasValue;
};

// Makes the source's event when the source is enabled.
// 0x0000000140D2DE00
OptionalEvent_140D2DE00* sub_0000000140D2DE00(Source_140D2DE00* pSource, OptionalEvent_140D2DE00* pResult)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> OptionalEvent_140D2DE00*
    {
        if (pSource->bEnabled)
        {
            void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
            RefCountObj_140D2DE00* pRep = pMemory ? new (pMemory) RefCountObj_140D2DE00(pSource) : nullptr;
            pResult->bHasValue = true;
            pResult->pObject = &pRep->tObject;
            pResult->pRep = pRep;
            return pResult;
        }
        pResult->bHasValue = false;
        return pResult;
    }();
}
