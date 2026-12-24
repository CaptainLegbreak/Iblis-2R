struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Argument_141068270;
struct Event_141068270
{
    void Broadcast(Argument_141068270& tA);   // 0x0000000141068270
};

// The sub-message this reads: only its id at +0x18.
struct Info_14108AA90
{
    char unk0x00[0x18];
    unsigned long long nId;                 // 0x18
};

// A protobuf message whose field at +0x28 is a sub-message (the default instance's when unset).
struct Message_14108AA90
{
    char unk0x00[0x28];
    Info_14108AA90* pInfo;                  // 0x28

    const Info_14108AA90& info() const;

    static Message_14108AA90* default_instance_;   // 0x0000000141D20B90
    // iblis: differs the same default instance (Message1411FD5E0); this unit names it by the message type it reads
};

__forceinline const Info_14108AA90& Message_14108AA90::info() const
{
    return pInfo != nullptr ? *pInfo : *default_instance_->pInfo;
}

struct Entry_14108AA90
{
    char unk0x00[0x18];
    unsigned long long nId;                 // 0x18
    char unk0x20[0x50 - 0x20];
};

struct Entries_14108AA90
{
    Entry_14108AA90* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};
void sub_0000000141087CD0(Entries_14108AA90* pEntries, const Info_14108AA90* pInfo);   // 0x0000000141087CD0

struct Impl_14108AA90
{
    char unk0x000[0x130];
    Event_141068270 tEvent;                 // 0x130
    char unk0x131[0x5D8 - 0x131];
    Entries_14108AA90 tEntries;             // 0x5D8
    char unk0x5E8[0x5F0 - 0x5E8];
    CRITICAL_SECTION* tSection[5];          // 0x5F0 (the critical section itself)
};

struct Owner_14108AA90
{
    void* pVtbl;                            // 0x00
    Impl_14108AA90* pImpl;                  // 0x08
};

// Adds the message's info to the list under the lock, unless an entry with its id is already there, and broadcasts it.
// 0x000000014108AA90
void sub_000000014108AA90(Owner_14108AA90* pThis, const Message_14108AA90* pMessage)
{
    Impl_14108AA90* pImpl = pThis->pImpl;
    CRITICAL_SECTION* pSection = (CRITICAL_SECTION*)pImpl->tSection;
    EnterCriticalSection(pSection);
    const Info_14108AA90& tInfo = pMessage->info();
    Entry_14108AA90* pEnd = pImpl->tEntries.pData + pImpl->tEntries.nCount;
    const unsigned long long nId = tInfo.nId;
    for (Entry_14108AA90* p = pImpl->tEntries.pData; p != pEnd; ++p)
    {
        if (p->nId == nId)
        {
            LeaveCriticalSection(pSection);
            return;
        }
    }
    sub_0000000141087CD0(&pImpl->tEntries, &pMessage->info());
    Event_141068270& tEvent = pImpl->tEvent;
    tEvent.Broadcast((Argument_141068270&)pMessage->info());
    LeaveCriticalSection(pSection);
}
