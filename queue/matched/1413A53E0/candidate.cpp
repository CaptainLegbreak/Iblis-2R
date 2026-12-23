// The web server's destructor: stops its timer, then destroys its members, last one first.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
inline void FreeMemory_1413A53E0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct ICallable_1413A53E0
{
    virtual void Destroy(int nFlags);
};
// A callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Callback_1413A53E0
{
    union { unsigned long long nValue; unsigned char bHeap : 1; };
    unsigned long long aStorage[4];

    ICallable_1413A53E0* Get() { return bHeap ? (ICallable_1413A53E0*)(nValue & ~1ull) : (ICallable_1413A53E0*)this; }
    ~Callback_1413A53E0()
    {
        ICallable_1413A53E0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct RefCount_1413A53E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nCount - 1 == 0)
                DeleteThis();
        }
    }
};
struct SharedPtr_1413A53E0
{
    void* pObject;                          // 0x00
    RefCount_1413A53E0* pRep;               // 0x08

    ~SharedPtr_1413A53E0() { if (pRep) pRep->Release(); }
};
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[16];                       // 0x18

    ~String_140035890()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

void sub_00000001413A7E10(char* pThis);   // 0x00000001413A7E10
// iblis: differs its matched body takes three arguments it does not use
struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
struct Table_14084BAD0;
void sub_00000001413A7F00(Table_14084BAD0* pThis);   // 0x00000001413A7F00
struct Map_1413A81D0;
void sub_00000001413A81D0(Map_1413A81D0* pMap);   // 0x00000001413A81D0
struct Table_1413A83C0;
void sub_00000001413A83C0(Table_1413A83C0* pThis);   // 0x00000001413A83C0
struct TaggedSlot140405C70;
void sub_0000000140405C70(TaggedSlot140405C70* pSlot);   // 0x0000000140405C70
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210

// The server's hash maps, each with its own destructor.
struct PendingMap_1413A53E0 { unsigned long long aWords[4]; ~PendingMap_1413A53E0() { sub_00000001413A7E10((char*)this); } };
struct ProtocolMap_1413A53E0 { unsigned long long aWords[4]; ~ProtocolMap_1413A53E0() { sub_0000000140900760((Map_140900760*)this); } };
struct ThirdMap_1413A53E0 { unsigned long long aWords[4]; ~ThirdMap_1413A53E0() { sub_00000001413A7F00((Table_14084BAD0*)this); } };
struct PeerMap_1413A53E0 { unsigned long long aWords[4]; ~PeerMap_1413A53E0() { sub_00000001413A81D0((Map_1413A81D0*)this); } };
struct RouteMap_1413A53E0 { unsigned long long aWords[4]; ~RouteMap_1413A53E0() { sub_00000001413A83C0((Table_1413A83C0*)this); } };
struct Slot_1413A53E0 { unsigned long long aWords[5]; ~Slot_1413A53E0() { sub_0000000140405C70((TaggedSlot140405C70*)this); } };
struct Owner_1413A53E0 { unsigned long long aWords[2]; ~Owner_1413A53E0() { sub_000000014131F210((Owner_000000014131F210*)this); } };

struct ILoop_1413A53E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void StopTimer(void* pTimer);   // +0x20
};

struct Server_1413A53E0
{
    ILoop_1413A53E0* pLoop;                 // 0x000
    char unk0x008[0x10];
    SharedPtr_1413A53E0 tSettings;          // 0x018
    Owner_1413A53E0 tOwner28;               // 0x028
    Owner_1413A53E0 tOwner38;               // 0x038
    Owner_1413A53E0 tOwner48;               // 0x048
    Callback_1413A53E0 tCallback58;         // 0x058
    Slot_1413A53E0 tSlot80;                 // 0x080
    Callback_1413A53E0 tCallbackA8;         // 0x0A8
    RouteMap_1413A53E0 tRoutes;             // 0x0D0
    char unk0x0F0[8];
    String_140035890 tName;                 // 0x0F8
    Callback_1413A53E0 tCallback120;        // 0x120
    SharedPtr_1413A53E0 tStats;             // 0x148
    PeerMap_1413A53E0 tPeers;               // 0x158
    ThirdMap_1413A53E0 tMap178;             // 0x178
    ProtocolMap_1413A53E0 tProtocols;       // 0x198
    void* pTimer;                           // 0x1B8
    PendingMap_1413A53E0 tPending;          // 0x1C0

    ~Server_1413A53E0();
};

// 0x00000001413A53E0
Server_1413A53E0::~Server_1413A53E0()
{
    pLoop->StopTimer(pTimer);
}
