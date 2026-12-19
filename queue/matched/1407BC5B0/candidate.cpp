extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_1407BC5B0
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

struct String_140035890
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};
struct View_140111C30
{
    const char* pText;
    unsigned long long nLength;
};
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

struct Object_1407BAE50;
void sub_00000001407BAE50(Object_1407BAE50* pThis);   // 0x00000001407BAE50

// What the event is built from: a weak reference to its target, a kind and a name.
struct Source_1407BC5B0
{
    char pad00[8];
    void* pTarget;                          // 0x08
    RefCount_1407BC5B0* pTargetRep;         // 0x10
    int nKind;                              // 0x18
    char pad1C[4];
    View_140111C30 tName;                   // 0x20
};

// The event: the target locked from its weak reference, the kind, a copy of the name and a payload left unset.
struct Event_1407BC5B0
{
    void* pTarget;                          // 0x00
    RefCount_1407BC5B0* pTargetRep;         // 0x08
    int nKind;                              // 0x10
    char pad14[4];
    String_140035890 tName;                 // 0x18
    char aPayload[0x90];                    // 0x40
};

struct EventRef_1407BC5B0
{
    Event_1407BC5B0* pEvent;
};

struct Unk1415B99E0 { void (**pVtbl)(Unk1415B99E0*, unsigned int); };
extern Unk1415B99E0 g_0000000142067AE8;   // 0x0000000142067AE8
typedef void (*DispatchFn_1407BC5B0)(Unk1415B99E0*, EventRef_1407BC5B0*);

// Builds the event from the source (locking its target, which is null once it has expired), hands it to the dispatcher
// and destroys it.
// 0x00000001407BC5B0
bool sub_00000001407BC5B0(Source_1407BC5B0* pSource)
{
    Event_1407BC5B0 tEvent;
    tEvent.pTarget = pSource->pTarget;
    tEvent.pTargetRep = pSource->pTargetRep;
    if (tEvent.pTargetRep && !tEvent.pTargetRep->IncrefNz())
        tEvent.pTarget = nullptr;
    tEvent.nKind = pSource->nKind;
    sub_0000000140111C30(&tEvent.tName, &pSource->tName);
    EventRef_1407BC5B0 tRef;
    tRef.pEvent = &tEvent;
    ((DispatchFn_1407BC5B0)g_0000000142067AE8.pVtbl[1])(&g_0000000142067AE8, &tRef);
    sub_00000001407BAE50((Object_1407BAE50*)&tEvent);
    return true;
}
