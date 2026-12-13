// 0x0000000140CC9B90  lane 2r-djd1
// Copies an event's flag into every 0x108-byte entry of the list at +0x170, then hands a callable
// that captures the flag to the handler at +0x190.

extern void* g_0000000141796B28[];   // 0x0000000141796B28

// A one-pointer callable (see 0x140CCA700): vtable, captured pointer.
struct Callable_140CC9B90
{
    void** pVtbl;
    void* pCapture;
    void* apStorage[3];                         // the rest of the callable; only its size shows here (the frame needs 0x28-0x30 bytes)
};

// Sets the flag of every entry in the list.
inline void SetFlags_140CC9B90(struct EntryList_140CC9B90* pList, unsigned char bValue);

struct Handler_140CC9B90;
void sub_00000001406B1B60(Handler_140CC9B90* pHandler, Callable_140CC9B90* pCallable);   // 0x00000001406B1B60

struct Entry_140CC9B90
{
    unsigned char bFlag;                        // 0x000
    char pad001[0x107];
};

struct EntryList_140CC9B90
{
    Entry_140CC9B90* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
};

inline void SetFlags_140CC9B90(EntryList_140CC9B90* pList, unsigned char bValue)
{
    Entry_140CC9B90* pEnd = pList->pData + pList->nCount;
    for (Entry_140CC9B90* pEntry = pList->pData; pEntry != pEnd; ++pEntry)
        pEntry->bFlag = bValue;
}

struct Event_140CC9B90
{
    char pad00[0x10];
    unsigned char* pFlag;                       // 0x10
};

struct Object_140CC9B90
{
    char pad000[0x170];
    EntryList_140CC9B90* pEntries;              // 0x170
    char pad178[0x18];
    Handler_140CC9B90* pHandler;                // 0x190

    void OnEvent(Event_140CC9B90* pEvent);
};

// 0x0000000140CC9B90
void Object_140CC9B90::OnEvent(Event_140CC9B90* pEvent)
{
    if (!pEntries)
        return;
    unsigned char bFlag = *pEvent->pFlag;
    SetFlags_140CC9B90(pEntries, bFlag);
    Callable_140CC9B90 tCallable;
    tCallable.pCapture = &bFlag;
    tCallable.pVtbl = g_0000000141796B28;
    sub_00000001406B1B60(pHandler, &tCallable);
}
