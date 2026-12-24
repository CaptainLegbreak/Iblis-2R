#include "D2R/BlzString.h"

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Set_140084690;
unsigned long long sub_0000000140084690(Set_140084690* pThis, const String_140C2E2D0& tKey);   // 0x0000000140084690
// iblis: differs the key is passed by reference to the entry's own text, the same ABI as the by-value view

extern const char g_0000000141718D40[];   // 0x0000000141718D40

struct Entry_140BB0BB0
{
    char pad00[0x38];
    String_140C2E2D0* pName;                // 0x38
};
struct EntryList_140BB0BB0
{
    char pad00[0x38];
    Entry_140BB0BB0** ppEntries;            // 0x38
    int nEntries;                           // 0x40
};
struct Manager_140BB0BB0;
void sub_0000000140BB15F0(Manager_140BB0BB0* pThis, Entry_140BB0BB0* pEntry, bool bRemove);   // 0x0000000140BB15F0
void sub_0000000140BB1D10(Manager_140BB0BB0* pThis);   // 0x0000000140BB1D10

// A message: its vtable, a text and one more pointer.
struct Message_140BB0BB0
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tText;                 // 0x08
    void* pExtra;                           // 0x30
    Message_140BB0BB0() : pVtbl(g_0000000141718D40), pExtra(nullptr) {}
    ~Message_140BB0BB0() { pVtbl = g_0000000141718D40; }
};
struct Listener_140BB0BB0
{
    virtual void Slot0();
    virtual void Notify(void** ppContext, Message_140BB0BB0* pMessage);
};
// The listener is held behind a tagged pointer: with the low bit set the first field points at it.
struct ListenerRef_140BB0BB0
{
    unsigned long long nTagged;
    Listener_140BB0BB0* Get()
    {
        if (*(const unsigned char*)&nTagged & 1)
            return (Listener_140BB0BB0*)(nTagged & ~1ull);
        return (Listener_140BB0BB0*)this;
    }
};
struct Manager_140BB0BB0
{
    char pad00[0x20];
    Set_140084690* pNames;                  // 0x20 (the set itself)
};

// Drops each listed entry's name from the manager's set and removes the entry, refreshes the manager, then sends the
// listener an empty message.
// 0x0000000140BB0BB0
void sub_0000000140BB0BB0(Manager_140BB0BB0* pThis, EntryList_140BB0BB0* pList, ListenerRef_140BB0BB0* pListener)
{
    Entry_140BB0BB0** pp = pList->ppEntries;
    Entry_140BB0BB0** ppEnd = pp + pList->nEntries;
    for (; pp != ppEnd; ++pp)
    {
        Entry_140BB0BB0* pEntry = *pp;
        sub_0000000140084690((Set_140084690*)((char*)pThis + 0x20), *pEntry->pName);
        sub_0000000140BB15F0(pThis, pEntry, true);
    }
    sub_0000000140BB1D10(pThis);
    Message_140BB0BB0 tMessage;
    void* pContext = nullptr;
    pListener->Get()->Notify(&pContext, &tMessage);
}
