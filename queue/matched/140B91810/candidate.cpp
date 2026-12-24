#include <initializer_list>
#include <new>

// Finds the value stored under one type's key (the global below) in a power-of-two bucketed hash map keyed by a
// 64-bit id, hashed with MurmurHash3's fmix64. The key is taken to be present: running off the chain is not handled.
struct HashNode_140B95090
{
    HashNode_140B95090* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

struct HashMap_140B95090
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    HashNode_140B95090** ppBuckets;         // 0x40
};

extern unsigned long long g_00000001418AC6F8;   // 0x00000001418AC6F8

inline unsigned long long HashKey_140B95090(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// 0x0000000140B95090
static __declspec(noinline) void* sub_0000000140B95090(const HashMap_140B95090* pMap)
{
    const unsigned long long nKey = g_00000001418AC6F8;
    HashNode_140B95090* pNode = pMap->ppBuckets[HashKey_140B95090(nKey) & (pMap->nBuckets - 1)];
    while (pNode)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
    __assume(0);
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Path_140BC1320 : String_1400357E0
{
    template <unsigned long long N>
    __forceinline Path_140BC1320(const char (&szText)[N])
    {
        sub_000000014005CDB0(this, szText, *szText ? N - 1 : 0);
    }
    __forceinline ~Path_140BC1320()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};

String_1400357E0* sub_00000001401F2BE0(String_1400357E0* pString, const char* pText);   // 0x00000001401F2BE0

typedef void (*CommandHandler_140BC1320)();
void sub_0000000140BC4310();   // 0x0000000140BC4310
void sub_0000000140BC46E0();   // 0x0000000140BC46E0
void sub_0000000140BC4810();   // 0x0000000140BC4810
void sub_0000000140BC4B00();   // 0x0000000140BC4B00
void sub_0000000140BC4F50();   // 0x0000000140BC4F50
void sub_0000000140BC51E0();   // 0x0000000140BC51E0
struct Command_140BC5470;
void sub_0000000140BC5470(Command_140BC5470* pCommand);   // 0x0000000140BC5470
struct Command_140BC5700;
void sub_0000000140BC5700(Command_140BC5700* pCommand);   // 0x0000000140BC5700
void sub_0000000140BC5990(Command_140BC5470* pCommand);   // 0x0000000140BC5990
void sub_0000000140BDD990();   // 0x0000000140BDD990
void sub_0000000140BDDD00();   // 0x0000000140BDDD00
void sub_0000000140BC1F80();   // 0x0000000140BC1F80
void sub_0000000140BDDF30(void* pCommand);   // 0x0000000140BDDF30
void sub_0000000140BDDF60(void* pCommand);   // 0x0000000140BDDF60
void sub_0000000140BDDF90(int nArg);   // 0x0000000140BDDF90

struct Object_1401F0130;
struct CommandEntry_140BC1320;
void sub_000000014005FB00(CommandEntry_140BC1320* pEntry);   // 0x000000014005FB00

// A chat command's name (a string with a 64-byte buffer) and the function that runs it.
struct CommandEntry_140BC1320
{
    char aName[0x58];               // 0x00
    CommandHandler_140BC1320 pfnHandler;   // 0x58

    __forceinline CommandEntry_140BC1320(const char* szName, CommandHandler_140BC1320 pfn)
    {
        sub_00000001401F2BE0((String_1400357E0*)aName, szName);
        pfnHandler = pfn;
    }
    __forceinline ~CommandEntry_140BC1320() { sub_000000014005FB00(this); }
};

struct Table;
struct ElementRange
{
    const CommandEntry_140BC1320* first;
    const CommandEntry_140BC1320* last;
};
Table* sub_00000001401F30A0(Table* self, const ElementRange& input);   // 0x00000001401F30A0

struct CommandGroup_140BC1320;
void sub_00000001401F0E80(CommandGroup_140BC1320* pGroup, const String_1400357E0* pPath);   // 0x00000001401F0E80

// Hash table: bucket count, buckets, element count and maximum load factor.
struct HashTable_140BDF980
{
    unsigned long long nBuckets;    // 0x00
    void** ppBuckets;               // 0x08
    unsigned long long nCount;      // 0x10
    float flMaxLoad;                // 0x18

    __forceinline HashTable_140BDF980() 
    {
        nBuckets = 8;
        nCount = 0;
        ppBuckets = nullptr;
        flMaxLoad = 1.0f;
    }
};

// String with a 64-byte buffer of its own.
struct FixedString_140BDF980
{
    char* pData;                    // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x40];             // 0x18

    __forceinline FixedString_140BDF980()
    {
        pData = aBuffer;
        nLength = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000003Full;
    }
};

struct View_140BDF980
{
    const void* pData;              // 0x00
    unsigned long long nCount;      // 0x08

    __forceinline View_140BDF980() { nCount = 0; pData = nullptr; }
};

struct Array_140BDF980
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    __forceinline Array_140BDF980() : pData(nullptr), nCount(0), nCapacity(0) {}
};

struct CommandGroup_140BC1320;
void sub_00000001401F0130(Object_1401F0130* pThis);   // 0x00000001401F0130

struct CommandGroup_140BC1320
{
    void* pVtbl;                    // 0x00
    HashTable_140BDF980 tHandlers;  // 0x08
    HashTable_140BDF980 tNames;     // 0x28
    bool bLoaded;                   // 0x48
    FixedString_140BDF980 sName;    // 0x50
    FixedString_140BDF980 sText;    // 0xA8
    Array_140BDF980 t100;           // 0x100
    int n118; int n11C; int n120; int n124;
    Array_140BDF980 t128;           // 0x128

    __forceinline CommandGroup_140BC1320(void* pVtable) : bLoaded(false), n118(0), n11C(0), n120(0), n124(0) { pVtbl = pVtable; }
    __forceinline ~CommandGroup_140BC1320() { sub_00000001401F0130((Object_1401F0130*)this); }

    __forceinline void Register(std::initializer_list<CommandEntry_140BC1320> tEntries)
    {
        sub_00000001401F30A0((Table*)&tHandlers, (const ElementRange&)tEntries);
    }
    void LoadFriends();
    void LoadTime();
    void LoadLadder();
    void LoadUberdiablo();
    void LoadDesecrated();
};

extern const char g_00000001416A2238[34];   // 0x00000001416A2238
extern const char g_00000001416A2B88[31];   // 0x00000001416A2B88
extern const char g_00000001416A2BA8[33];   // 0x00000001416A2BA8
extern const char g_00000001416A1D50[37];   // 0x00000001416A1D50
extern const char g_00000001416A2BD0[37];   // 0x00000001416A2BD0

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadFriends()
{
    Register({
        { "List", &sub_0000000140BC4310 },
        { "Add", &sub_0000000140BC46E0 },
        { "Remove", &sub_0000000140BC4810 },
        { "Msg", &sub_0000000140BC4B00 },
        { "InviteReceivedList", &sub_0000000140BC4F50 },
        { "InviteSentList", &sub_0000000140BC51E0 },
        { "InviteAccept", (CommandHandler_140BC1320)&sub_0000000140BC5470 },
        { "InviteReject", (CommandHandler_140BC1320)&sub_0000000140BC5700 },
        { "InviteSentRevoke", (CommandHandler_140BC1320)&sub_0000000140BC5990 },
    });
    Path_140BC1320 tPath(g_00000001416A2238);   // "data/global/commands/friends.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadTime()
{
    Register({
        { "Time", &sub_0000000140BDD990 },
    });
    Path_140BC1320 tPath(g_00000001416A2B88);   // "data/global/commands/time.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadLadder()
{
    Register({
        { "Ladder", &sub_0000000140BDDD00 },
    });
    Path_140BC1320 tPath(g_00000001416A2BA8);   // "data/global/commands/ladder.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadUberdiablo()
{
    Register({
        { "UberDiablo", &sub_0000000140BC1F80 },
    });
    Path_140BC1320 tPath(g_00000001416A1D50);   // "data/global/commands/uberdiablo.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadDesecrated()
{
    Register({
        { "Desecrated", (CommandHandler_140BC1320)&sub_0000000140BDDF30 },
        { "DesecratedOnline", (CommandHandler_140BC1320)&sub_0000000140BDDF60 },
        { "DesecratedOffline", (CommandHandler_140BC1320)&sub_0000000140BDDF90 },
    });
    Path_140BC1320 tPath(g_00000001416A2BD0);   // "data/global/commands/desecrated.json"
    sub_00000001401F0E80(this, &tPath);
}

extern char g_000000014169F458[];   // 0x000000014169F458
extern char g_000000014169F1D8[];   // 0x000000014169F1D8
extern char g_000000014169F308[];   // 0x000000014169F308
extern char g_000000014169F3A8[];   // 0x000000014169F3A8
extern char g_000000014169F3B8[];   // 0x000000014169F3B8

// Bit 0 of the first word set: a heap pointer (1 alone is empty); clear: the function object lives in the slot itself.
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
    __forceinline void Clear()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Session_140B91810;
struct PayloadInfo_14007FF80;
struct Message_140B94560;
// A function object behind the interface that slots call; its vtable is at 0x000000014169F248.
extern void* g_000000014169F248[];   // 0x000000014169F248
void sub_0000000140B94560();   // 0x0000000140B94560

// std::bind(&handler, pSession, _1): the arguments are laid out last one first.
struct Placeholder_140B91810 {};
struct Bound_140B91810
{
    alignas(8) Placeholder_140B91810 tFirst;   // 0x00
    Session_140B91810* pSession;               // 0x08
};
struct Binder_140B91810
{
    void (*pfn)();                  // 0x00
    Bound_140B91810 tBound;         // 0x08

    __forceinline Binder_140B91810(void (*p)(), Session_140B91810* pOwner) : pfn(p) { tBound.pSession = pOwner; }
    __forceinline Binder_140B91810(const Binder_140B91810& other) : pfn(other.pfn), tBound(other.tBound) {}
};
struct Callable_140B91810
{
    void* pVtbl;                    // 0x00
    Binder_140B91810 tFunction;     // 0x08
    __forceinline Callable_140B91810(const Binder_140B91810& t) : tFunction(t) { pVtbl = g_000000014169F248; }
};
struct Payload_140B91810
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline Payload_140B91810() {}
    __forceinline Payload_140B91810(Binder_140B91810 tFunction) { new (this) Callable_140B91810(tFunction); }
    __forceinline ~Payload_140B91810() { ((Slot_14007FF80*)this)->Clear(); }
};
struct FunctionStorage;
struct Owner_141067400
{
    FunctionStorage* sub_0000000141067400(FunctionStorage* pOut, Slot_14007FF80& tCallback);   // 0x0000000141067400
};

struct Session_140B91810
{
    char aUnknown00[0x2878];
    HashMap_140B95090* pServices;   // 0x2AF8

    __forceinline void Subscribe()
    {
        if (pServices)
        {
            Owner_141067400* pEvents = (Owner_141067400*)sub_0000000140B95090(pServices);
            Payload_140B91810 tCallback(Binder_140B91810(&sub_0000000140B94560, this));
            Payload_140B91810 tRemove;
            pEvents->sub_0000000141067400((FunctionStorage*)&tRemove, *(Slot_14007FF80*)&tCallback);
        }
    }
};
void sub_0000000140BC20A0();   // 0x0000000140BC20A0
void sub_0000000140BC0830();   // 0x0000000140BC0830

// Subscribes the session to its service's events and registers every group of chat commands.
// 0x0000000140B91810
void sub_0000000140B91810(Session_140B91810* pSession)
{
    pSession->Subscribe();
    CommandGroup_140BC1320 tFriends(g_000000014169F458);
    tFriends.LoadFriends();
    sub_0000000140BC20A0();
    sub_0000000140BC0830();
    CommandGroup_140BC1320 tTime(g_000000014169F1D8);
    tTime.LoadTime();
    CommandGroup_140BC1320 tLadder(g_000000014169F308);
    tLadder.LoadLadder();
    CommandGroup_140BC1320 tUberdiablo(g_000000014169F3A8);
    tUberdiablo.LoadUberdiablo();
    CommandGroup_140BC1320 tDesecrated(g_000000014169F3B8);
    tDesecrated.LoadDesecrated();
}
