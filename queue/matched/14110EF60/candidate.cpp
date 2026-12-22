// iblis: std:c++17
extern "C" __declspec(dllimport) void EnterCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pSection);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Section_14110EF60
{
    char aData[0x28];
};
struct Lock_14110EF60
{
    Section_14110EF60* pSection;
    Lock_14110EF60(Section_14110EF60& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14110EF60() { LeaveCriticalSection(pSection); }
};

struct Argument_14110BD90;
struct Event_14110BD90
{
    void Broadcast(Argument_14110BD90& tA, int nB);   // 0x000000014110BD90
};

struct Holder_14110C1E0
{
    Holder_14110C1E0* pNext;                // 0x00
};
Holder_14110C1E0* sub_000000014110C1E0(Holder_14110C1E0* pThis);   // 0x000000014110C1E0
struct Iterator_14110BB20
{
    Holder_14110C1E0* node;
    Holder_14110C1E0** bucket;
    Holder_14110C1E0** end;
};
struct Table_14110BB20
{
    unsigned long long bucketCount;         // 0x00
    void** buckets;                         // 0x08
    unsigned long long size;                // 0x10

    void Erase(const Iterator_14110BB20& it);
    void Remove(const void* pKey);
};
Iterator_14110BB20* sub_000000014110BB20(Table_14110BB20* self, Iterator_14110BB20* result, const void* key);   // 0x000000014110BB20

// One value of the walk, held in a struct as an iterator class would.
template <class T>
struct Held_14110EF60
{
    T v;
};

inline void Table_14110BB20::Erase(const Iterator_14110BB20& it)
{
    Held_14110EF60<Holder_14110C1E0**> tLink;
    tLink.v = it.bucket;
    Held_14110EF60<Holder_14110C1E0*> tNode;
    tNode.v = *tLink.v;
    while (tNode.v)
    {
        Held_14110EF60<Holder_14110C1E0*> tNext;
        tNext.v = tNode.v->pNext;
        if (tNode.v == it.node)
        {
            sub_000000014110C1E0(tNode.v);
            sub_0000000140BB4BD0()->Free(tNode.v);
            *tLink.v = tNext.v;
            --size;
            break;
        }
        tLink.v = &tNode.v->pNext;
        tNode.v = tNext.v;
    }
}

inline void Table_14110BB20::Remove(const void* pKey)
{
    Iterator_14110BB20 it;
    sub_000000014110BB20(this, &it, pKey);
    if (it.node)
        Erase(it);
}

struct Object_1411FC790
{
    static Object_1411FC790* default_instance_;   // 0x0000000141E0FDC0

    char aUnknown00[0x10];
    unsigned int aHasBits[1];               // 0x10
    char aUnknown14[0x28 - 0x14];
    Argument_14110BD90* pChannel;           // 0x28
    int nReason;                            // 0x30

    bool HasReason() const { return (aHasBits[0] & 4) != 0; }
    Argument_14110BD90& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Service_14110EF60
{
    char aUnknown000[0xE0];
    Event_14110BD90 tClosed;                // 0x0E0
    char aUnknown0E1[0x590 - 0xE1];
    Table_14110BB20 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14110EF60 tSection;             // 0x5B0
};
struct Listener_14110EF60
{
    void* pVtbl;                            // 0x00
    Service_14110EF60* pService;            // 0x08
};

// A message that a channel has closed: when it gives the reason, tells the listeners, then drops the channel from the
// table under the lock.
// 0x000000014110EF60
void sub_000000014110EF60(Listener_14110EF60* pListener, const Object_1411FC790* pMessage)
{
    Service_14110EF60* pService = pListener->pService;
    if (pMessage->HasReason())
    {
        pService->tClosed.Broadcast(pMessage->GetChannel(), pMessage->nReason);
        Lock_14110EF60 tLock(pService->tSection);
        pService->tChannels.Remove(&pMessage->GetChannel());
    }
}
