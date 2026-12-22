struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Argument_1410EC550;
struct Event_1410EC550
{
    void Broadcast(Argument_1410EC550& tA);   // 0x00000001410EC550
};

// The sub-message this reads: only its id at +0x18.
struct Info_14110EE50
{
    char unk0x00[0x18];
    unsigned long long nId;                 // 0x18
};

// A protobuf message whose field at +0x28 is a sub-message (the default instance's when unset).
struct Message_14110EE50
{
    char unk0x00[0x28];
    Info_14110EE50* pInfo;                  // 0x28

    const Info_14110EE50& info() const;

    static Message_14110EE50* default_instance_;   // 0x0000000141E0FDC8
    // iblis: differs the same default instance (Message1411FD5E0); this unit names it by the message type it reads
};

__forceinline const Info_14110EE50& Message_14110EE50::info() const
{
    return pInfo != nullptr ? *pInfo : *default_instance_->pInfo;
}

struct Entry_14110EE50
{
    char unk0x00[0x18];
    unsigned long long nId;                 // 0x18
    char unk0x20[0x50 - 0x20];
};

struct Entries_14110EE50
{
    Entry_14110EE50* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};
void sub_000000014110C090(Entries_14110EE50* pEntries, const Info_14110EE50* pInfo);   // 0x000000014110C090

struct Impl_14110EE50
{
    char unk0x000[0x130];
    Event_1410EC550 tEvent;                 // 0x130
    char unk0x131[0x5D8 - 0x131];
    Entries_14110EE50 tEntries;             // 0x5D8
    char unk0x5E8[0x5F0 - 0x5E8];
    CRITICAL_SECTION* tSection[5];          // 0x5F0 (the critical section itself)
};

struct Owner_14110EE50
{
    void* pVtbl;                            // 0x00
    Impl_14110EE50* pImpl;                  // 0x08
};

// Adds the message's info to the list under the lock, unless an entry with its id is already there, and broadcasts it.
// 0x000000014110EE50
void sub_000000014110EE50(Owner_14110EE50* pThis, const Message_14110EE50* pMessage)
{
    Impl_14110EE50* pImpl = pThis->pImpl;
    CRITICAL_SECTION* pSection = (CRITICAL_SECTION*)pImpl->tSection;
    EnterCriticalSection(pSection);
    const Info_14110EE50& tInfo = pMessage->info();
    Entry_14110EE50* pEnd = pImpl->tEntries.pData + pImpl->tEntries.nCount;
    const unsigned long long nId = tInfo.nId;
    for (Entry_14110EE50* p = pImpl->tEntries.pData; p != pEnd; ++p)
    {
        if (p->nId == nId)
        {
            LeaveCriticalSection(pSection);
            return;
        }
    }
    sub_000000014110C090(&pImpl->tEntries, &pMessage->info());
    Event_1410EC550& tEvent = pImpl->tEvent;
    tEvent.Broadcast((Argument_1410EC550&)pMessage->info());
    LeaveCriticalSection(pSection);
}
