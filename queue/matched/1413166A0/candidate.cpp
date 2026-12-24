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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
inline void FreeMemory_1413166A0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct ICallable_1413166A0
{
    virtual void Destroy(int nFlags);
};
// A callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Callback_1413166A0
{
    union { unsigned long long nValue; unsigned char bHeap : 1; };
    unsigned long long aStorage[4];

    ICallable_1413166A0* Get() { return bHeap ? (ICallable_1413166A0*)(nValue & ~1ull) : (ICallable_1413166A0*)this; }
    ~Callback_1413166A0()
    {
        ICallable_1413166A0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct RefCount_1413166A0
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
struct SharedPtr_1413166A0
{
    void* pObject;                          // 0x00
    RefCount_1413166A0* pRep;               // 0x08

    ~SharedPtr_1413166A0() { if (pRep) pRep->Release(); }
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[16];                       // 0x18

    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

void sub_00000001413190D0(char* pThis);   // 0x00000001413190D0
// iblis: differs its matched body takes three arguments it does not use
struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
struct Table_1407DA990;
void sub_00000001413191C0(Table_1407DA990* pThis);   // 0x00000001413191C0
struct Map_141319490;
void sub_0000000141319490(Map_141319490* pMap);   // 0x0000000141319490
struct Table_141319680;
void sub_0000000141319680(Table_141319680* pThis);   // 0x0000000141319680
struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60

// The server's hash maps, each with its own destructor.
struct PendingMap_1413166A0 { unsigned long long aWords[4]; ~PendingMap_1413166A0() { sub_00000001413190D0((char*)this); } };
struct ProtocolMap_1413166A0 { unsigned long long aWords[4]; ~ProtocolMap_1413166A0() { sub_000000014088F1C0((Map_14088F1C0*)this); } };
struct ThirdMap_1413166A0 { unsigned long long aWords[4]; ~ThirdMap_1413166A0() { sub_00000001413191C0((Table_1407DA990*)this); } };
struct PeerMap_1413166A0 { unsigned long long aWords[4]; ~PeerMap_1413166A0() { sub_0000000141319490((Map_141319490*)this); } };
struct RouteMap_1413166A0 { unsigned long long aWords[4]; ~RouteMap_1413166A0() { sub_0000000141319680((Table_141319680*)this); } };
struct Slot_1413166A0 { unsigned long long aWords[5]; ~Slot_1413166A0() { sub_000000014007E4D0((TaggedSlot14007E4D0*)this); } };
struct Owner_1413166A0 { unsigned long long aWords[2]; ~Owner_1413166A0() { sub_0000000141298C60((Owner_0000000141298C60*)this); } };

struct ILoop_1413166A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void StopTimer(void* pTimer);   // +0x20
};

struct Server_1413166A0
{
    ILoop_1413166A0* pLoop;                 // 0x000
    char unk0x008[0x10];
    SharedPtr_1413166A0 tSettings;          // 0x018
    Owner_1413166A0 tOwner28;               // 0x028
    Owner_1413166A0 tOwner38;               // 0x038
    Owner_1413166A0 tOwner48;               // 0x048
    Callback_1413166A0 tCallback58;         // 0x058
    Slot_1413166A0 tSlot80;                 // 0x080
    Callback_1413166A0 tCallbackA8;         // 0x0A8
    RouteMap_1413166A0 tRoutes;             // 0x0D0
    char unk0x0F0[8];
    String_1400357E0 tName;                 // 0x0F8
    Callback_1413166A0 tCallback120;        // 0x120
    SharedPtr_1413166A0 tStats;             // 0x148
    PeerMap_1413166A0 tPeers;               // 0x158
    ThirdMap_1413166A0 tMap178;             // 0x178
    ProtocolMap_1413166A0 tProtocols;       // 0x198
    void* pTimer;                           // 0x1B8
    PendingMap_1413166A0 tPending;          // 0x1C0

    ~Server_1413166A0();
};

// 0x00000001413166A0
Server_1413166A0::~Server_1413166A0()
{
    pLoop->StopTimer(pTimer);
}
