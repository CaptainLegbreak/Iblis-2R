#include "D2R/BlzString.h"

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Set_140095230;
unsigned long long sub_0000000140095230(Set_140095230* pThis, const String_140CA9E50& tKey);   // 0x0000000140095230
// iblis: differs the key is passed by reference to the entry's own text, the same ABI as the by-value view

extern const char g_0000000141805C40[];   // 0x0000000141805C40

struct Entry_140C2BAA0
{
    char pad00[0x38];
    String_140CA9E50* pName;                // 0x38
};
struct EntryList_140C2BAA0
{
    char pad00[0x38];
    Entry_140C2BAA0** ppEntries;            // 0x38
    int nEntries;                           // 0x40
};
struct Manager_140C2BAA0;
void sub_0000000140C2C4E0(Manager_140C2BAA0* pThis, Entry_140C2BAA0* pEntry, bool bRemove);   // 0x0000000140C2C4E0
void sub_0000000140C2CC00(Manager_140C2BAA0* pThis);   // 0x0000000140C2CC00

// A message: its vtable, a text and one more pointer.
struct Message_140C2BAA0
{
    const void* pVtbl;                      // 0x00
    String_140035890 tText;                 // 0x08
    void* pExtra;                           // 0x30
    Message_140C2BAA0() : pVtbl(g_0000000141805C40), pExtra(nullptr) {}
    ~Message_140C2BAA0() { pVtbl = g_0000000141805C40; }
};
struct Listener_140C2BAA0
{
    virtual void Slot0();
    virtual void Notify(void** ppContext, Message_140C2BAA0* pMessage);
};
// The listener is held behind a tagged pointer: with the low bit set the first field points at it.
struct ListenerRef_140C2BAA0
{
    unsigned long long nTagged;
    Listener_140C2BAA0* Get()
    {
        if (*(const unsigned char*)&nTagged & 1)
            return (Listener_140C2BAA0*)(nTagged & ~1ull);
        return (Listener_140C2BAA0*)this;
    }
};
struct Manager_140C2BAA0
{
    char pad00[0x20];
    Set_140095230* pNames;                  // 0x20 (the set itself)
};

// Drops each listed entry's name from the manager's set and removes the entry, refreshes the manager, then sends the
// listener an empty message.
// 0x0000000140C2BAA0
void sub_0000000140C2BAA0(Manager_140C2BAA0* pThis, EntryList_140C2BAA0* pList, ListenerRef_140C2BAA0* pListener)
{
    Entry_140C2BAA0** pp = pList->ppEntries;
    Entry_140C2BAA0** ppEnd = pp + pList->nEntries;
    for (; pp != ppEnd; ++pp)
    {
        Entry_140C2BAA0* pEntry = *pp;
        sub_0000000140095230((Set_140095230*)((char*)pThis + 0x20), *pEntry->pName);
        sub_0000000140C2C4E0(pThis, pEntry, true);
    }
    sub_0000000140C2CC00(pThis);
    Message_140C2BAA0 tMessage;
    void* pContext = nullptr;
    pListener->Get()->Notify(&pContext, &tMessage);
}
