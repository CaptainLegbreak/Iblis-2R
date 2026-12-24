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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Section_14108AB80
{
    char aData[0x28];
};
struct Lock_14108AB80
{
    Section_14108AB80* pSection;
    Lock_14108AB80(Section_14108AB80& t) : pSection(&t) { EnterCriticalSection(&t); }
    ~Lock_14108AB80() { LeaveCriticalSection(pSection); }
};

struct Argument_1410879D0;
struct Event_1410879D0
{
    void Broadcast(Argument_1410879D0& tA, int nB);   // 0x00000001410879D0
};

struct Holder_141087E20
{
    Holder_141087E20* pNext;                // 0x00
};
Holder_141087E20* sub_0000000141087E20(Holder_141087E20* pThis);   // 0x0000000141087E20
struct Iterator_141087760
{
    Holder_141087E20* node;
    Holder_141087E20** bucket;
    Holder_141087E20** end;
};
struct Table_141087760
{
    unsigned long long bucketCount;         // 0x00
    void** buckets;                         // 0x08
    unsigned long long size;                // 0x10

    void Erase(const Iterator_141087760& it);
    void Remove(const void* pKey);
};
Iterator_141087760* sub_0000000141087760(Table_141087760* self, Iterator_141087760* result, const void* key);   // 0x0000000141087760

// One value of the walk, held in a struct as an iterator class would.
template <class T>
struct Held_14108AB80
{
    T v;
};

inline void Table_141087760::Erase(const Iterator_141087760& it)
{
    Held_14108AB80<Holder_141087E20**> tLink;
    tLink.v = it.bucket;
    Held_14108AB80<Holder_141087E20*> tNode;
    tNode.v = *tLink.v;
    while (tNode.v)
    {
        Held_14108AB80<Holder_141087E20*> tNext;
        tNext.v = tNode.v->pNext;
        if (tNode.v == it.node)
        {
            sub_0000000141087E20(tNode.v);
            sub_0000000140B3AC60()->Free(tNode.v);
            *tLink.v = tNext.v;
            --size;
            break;
        }
        tLink.v = &tNode.v->pNext;
        tNode.v = tNext.v;
    }
}

inline void Table_141087760::Remove(const void* pKey)
{
    Iterator_141087760 it;
    sub_0000000141087760(this, &it, pKey);
    if (it.node)
        Erase(it);
}

struct Object_141177F50
{
    static Object_141177F50* default_instance_;   // 0x0000000141D20B98

    char aUnknown00[0x10];
    unsigned int aHasBits[1];               // 0x10
    char aUnknown14[0x28 - 0x14];
    Argument_1410879D0* pChannel;           // 0x28
    int nReason;                            // 0x30

    bool HasReason() const { return (aHasBits[0] & 4) != 0; }
    Argument_1410879D0& GetChannel() const { return pChannel ? *pChannel : *default_instance_->pChannel; }
};
struct Service_14108AB80
{
    char aUnknown000[0xE0];
    Event_1410879D0 tClosed;                // 0x0E0
    char aUnknown0E1[0x590 - 0xE1];
    Table_141087760 tChannels;              // 0x590
    char aUnknown5A8[0x5B0 - 0x5A8];
    Section_14108AB80 tSection;             // 0x5B0
};
struct Listener_14108AB80
{
    void* pVtbl;                            // 0x00
    Service_14108AB80* pService;            // 0x08
};

// A message that a channel has closed: when it gives the reason, tells the listeners, then drops the channel from the
// table under the lock.
// 0x000000014108AB80
void sub_000000014108AB80(Listener_14108AB80* pListener, const Object_141177F50* pMessage)
{
    Service_14108AB80* pService = pListener->pService;
    if (pMessage->HasReason())
    {
        pService->tClosed.Broadcast(pMessage->GetChannel(), pMessage->nReason);
        Lock_14108AB80 tLock(pService->tSection);
        pService->tChannels.Remove(&pMessage->GetChannel());
    }
}
