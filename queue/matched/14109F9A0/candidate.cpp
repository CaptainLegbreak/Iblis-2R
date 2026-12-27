#include <new>
#include <string.h>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8

// A protobuf message with one number, the account id.
struct Message_00000001410F1350
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits[1];               // 0x10
    int n14;                                // 0x14
    unsigned int f_18;                      // 0x18

    Message_00000001410F1350() : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        SharedCtor();
    }
    Message_00000001410F1350(const Message_00000001410F1350& tFrom) : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        n14 = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    ~Message_00000001410F1350()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&internal_metadata);
    }

    void set_18(unsigned int nValue)
    {
        has_bits[0] |= 1u;
        f_18 = nValue;
    }
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Array_140BBDD60
{
    Message_00000001410F1350* pData;        // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __declspec(noalias) void Reserve(unsigned long long nRequired);   // 0x0000000140BBDD60

    void Add(const Message_00000001410F1350& tMessage)
    {
        if (nCount == nCapacity)
            Reserve(nCapacity + 1);
        new (&pData[nCount]) Message_00000001410F1350(tMessage);
        ++nCount;
    }
};
struct Array_1410A0850;
void sub_00000001410A0850(Array_1410A0850* pArray);   // 0x00000001410A0850

struct Presence_14109F9A0
{
    char _unk0x00[0x18];
    unsigned int nAccountId;                // 0x18
};
struct Iterator_14109F9A0
{
    void* const* it;

    explicit Iterator_14109F9A0(void* const* p) : it(p) {}
    const Presence_14109F9A0& operator*() const { return *static_cast<const Presence_14109F9A0*>(*it); }
    Iterator_14109F9A0& operator++()
    {
        ++it;
        return *this;
    }
    bool operator!=(const Iterator_14109F9A0& tOther) const { return it != tOther.it; }
};
struct Notification_14109F9A0
{
    char _unk0x00[0x20];
    Presence_14109F9A0** ppItems;           // 0x20
    int nItems;                             // 0x28

    Iterator_14109F9A0 begin() const { return Iterator_14109F9A0(reinterpret_cast<void* const*>(ppItems)); }
    Iterator_14109F9A0 end() const { return Iterator_14109F9A0(reinterpret_cast<void* const*>(ppItems) + nItems); }
};

struct Section_14109F9A0
{
    void* aSection[5];
};
struct Argument_141068270;   // the listeners get the list of changed accounts
struct Event_141068270
{
    void Broadcast(Argument_141068270& tA);   // 0x0000000141068270
};

struct Service_14109F9A0
{
    char _unk0x000[0x90];
    Array_140BBDD60 tAccounts;              // 0x090
    char _unk0x0A8[0x328 - 0xA8];
    Section_14109F9A0 tSection;             // 0x328
    Event_141068270 tChanged;               // 0x350
};
void sub_000000014109F890(Service_14109F9A0* pThis, const Presence_14109F9A0* pItem);   // 0x000000014109F890

inline void AddAccount(Array_140BBDD60& tAccounts, unsigned int nAccountId)
{
    Message_00000001410F1350 tAccount;
    tAccount.set_18(nAccountId);
    tAccounts.Add(tAccount);
}

// Takes in every entry of the notification and tells the listeners which accounts changed.
// 0x000000014109F9A0
void sub_000000014109F9A0(Service_14109F9A0* pThis, const Notification_14109F9A0* pNotification)
{
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&pThis->tSection));
    sub_00000001410A0850(reinterpret_cast<Array_1410A0850*>(&pThis->tAccounts));
    for (const Presence_14109F9A0& tItem : *pNotification)
    {
        sub_000000014109F890(pThis, &tItem);
        AddAccount(pThis->tAccounts, tItem.nAccountId);
    }
    pThis->tChanged.Broadcast(reinterpret_cast<Argument_141068270&>(pThis->tAccounts));
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&pThis->tSection));
}
