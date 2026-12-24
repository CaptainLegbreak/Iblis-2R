extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_14074C5C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    // Takes a use only while the count is non-zero (std::_Ref_count_base::_Incref_nz).
    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct String_1400357E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};
struct View_1400F2880
{
    const char* pText;
    unsigned long long nLength;
};
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// What the event is built from: a weak reference to its target, a kind and a name.
struct Source_14074C5C0
{
    char pad00[8];
    void* pTarget;                          // 0x08
    RefCount_14074C5C0* pTargetRep;         // 0x10
    int nKind;                              // 0x18
    char pad1C[4];
    View_1400F2880 tName;                   // 0x20
};

// The event: the target locked from its weak reference, the kind, a copy of the name and a payload left unset;
// its destructor is inlined here.
struct Event_14074C5C0
{
    void* pTarget;                          // 0x00
    RefCount_14074C5C0* pTargetRep;         // 0x08
    int nKind;                              // 0x10
    char pad14[4];
    String_1400357E0 tName;                 // 0x18
    char aPayload[0x90];                    // 0x40

    ~Event_14074C5C0()
    {
        if (static_cast<long long>(tName.nCapacity) >= 0)
        {
            char* pMemory = tName.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        RefCount_14074C5C0* pRep = pTargetRep;
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct EventRef_14074C5C0
{
    Event_14074C5C0* pEvent;
};

struct Unk14152B270 { void (**pVtbl)(Unk14152B270*, unsigned int); };
extern Unk14152B270 g_0000000141F784F8;   // 0x0000000141F784F8
typedef void (*DispatchFn_14074C5C0)(Unk14152B270*, EventRef_14074C5C0*);

// Builds the event from the source (locking its target, which is null once it has expired) and hands it to the
// dispatcher.
// 0x000000014074C5C0
bool sub_000000014074C5C0(Source_14074C5C0* pSource)
{
    Event_14074C5C0 tEvent;
    tEvent.pTarget = pSource->pTarget;
    tEvent.pTargetRep = pSource->pTargetRep;
    if (tEvent.pTargetRep && !tEvent.pTargetRep->IncrefNz())
        tEvent.pTarget = nullptr;
    tEvent.nKind = pSource->nKind;
    sub_00000001400F2880(&tEvent.tName, &pSource->tName);
    EventRef_14074C5C0 tRef;
    tRef.pEvent = &tEvent;
    ((DispatchFn_14074C5C0)g_0000000141F784F8.pVtbl[1])(&g_0000000141F784F8, &tRef);
    return true;
}
