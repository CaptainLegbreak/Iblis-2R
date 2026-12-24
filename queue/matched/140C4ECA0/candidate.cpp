// 0x0000000140C4ECA0  lane 2r-djd1
// Copies an event's flag into every 0x108-byte entry of the list at +0x170, then hands a callable
// that captures the flag to the handler at +0x190.

extern void* g_00000001416A97A8[];   // 0x00000001416A97A8

// A one-pointer callable (see 0x140C4F810): vtable, captured pointer.
struct Callable_140C4ECA0
{
    void** pVtbl;
    void* pCapture;
    void* apStorage[3];                         // the rest of the callable; only its size shows here (the frame needs 0x28-0x30 bytes)
};

// Sets the flag of every entry in the list.
inline void SetFlags_140C4ECA0(struct EntryList_140C4ECA0* pList, unsigned char bValue);

struct Handler_140C4ECA0;
void sub_00000001406423A0(Handler_140C4ECA0* pHandler, Callable_140C4ECA0* pCallable);   // 0x00000001406423A0

struct Entry_140C4ECA0
{
    unsigned char bFlag;                        // 0x000
    char pad001[0x107];
};

struct EntryList_140C4ECA0
{
    Entry_140C4ECA0* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
};

inline void SetFlags_140C4ECA0(EntryList_140C4ECA0* pList, unsigned char bValue)
{
    Entry_140C4ECA0* pEnd = pList->pData + pList->nCount;
    for (Entry_140C4ECA0* pEntry = pList->pData; pEntry != pEnd; ++pEntry)
        pEntry->bFlag = bValue;
}

struct Event_140C4ECA0
{
    char pad00[0x10];
    unsigned char* pFlag;                       // 0x10
};

struct Object_140C4ECA0
{
    char pad000[0x170];
    EntryList_140C4ECA0* pEntries;              // 0x170
    char pad178[0x18];
    Handler_140C4ECA0* pHandler;                // 0x190

    void OnEvent(Event_140C4ECA0* pEvent);
};

// 0x0000000140C4ECA0
void Object_140C4ECA0::OnEvent(Event_140C4ECA0* pEvent)
{
    if (!pEntries)
        return;
    unsigned char bFlag = *pEvent->pFlag;
    SetFlags_140C4ECA0(pEntries, bFlag);
    Callable_140C4ECA0 tCallable;
    tCallable.pCapture = &bFlag;
    tCallable.pVtbl = g_00000001416A97A8;
    sub_00000001406423A0(pHandler, &tCallable);
}
