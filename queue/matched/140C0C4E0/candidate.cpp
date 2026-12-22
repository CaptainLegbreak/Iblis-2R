#include <initializer_list>
#include <new>

// Finds the value stored under one type's key (the global below) in a power-of-two bucketed hash map keyed by a
// 64-bit id, hashed with MurmurHash3's fmix64. The key is taken to be present: running off the chain is not handled.
struct HashNode_140C0FD50
{
    HashNode_140C0FD50* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

struct HashMap_140C0FD50
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    HashNode_140C0FD50** ppBuckets;         // 0x40
};

extern unsigned long long g_000000014199B788;   // 0x000000014199B788

inline unsigned long long HashKey_140C0FD50(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// 0x0000000140C0FD50
static __declspec(noinline) void* sub_0000000140C0FD50(const HashMap_140C0FD50* pMap)
{
    const unsigned long long nKey = g_000000014199B788;
    HashNode_140C0FD50* pNode = pMap->ppBuckets[HashKey_140C0FD50(nKey) & (pMap->nBuckets - 1)];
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Path_140C3C750 : String_140035890
{
    template <unsigned long long N>
    __forceinline Path_140C3C750(const char (&szText)[N])
    {
        sub_000000014005CDA0(this, szText, *szText ? N - 1 : 0);
    }
    __forceinline ~Path_140C3C750()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

String_140035890* sub_0000000140237890(String_140035890* pString, const char* pText);   // 0x0000000140237890

typedef void (*CommandHandler_140C3C750)();
void sub_0000000140C3F740();   // 0x0000000140C3F740
void sub_0000000140C3FB10();   // 0x0000000140C3FB10
void sub_0000000140C3FC40();   // 0x0000000140C3FC40
void sub_0000000140C3FF30();   // 0x0000000140C3FF30
void sub_0000000140C40380();   // 0x0000000140C40380
void sub_0000000140C40610();   // 0x0000000140C40610
struct Command_140C408A0;
void sub_0000000140C408A0(Command_140C408A0* pCommand);   // 0x0000000140C408A0
struct Command_140C40B30;
void sub_0000000140C40B30(Command_140C40B30* pCommand);   // 0x0000000140C40B30
void sub_0000000140C40DC0(Command_140C408A0* pCommand);   // 0x0000000140C40DC0
void sub_0000000140C58D90();   // 0x0000000140C58D90
void sub_0000000140C59100();   // 0x0000000140C59100
void sub_0000000140C3D3B0();   // 0x0000000140C3D3B0
void sub_0000000140C59330(void* pCommand);   // 0x0000000140C59330
void sub_0000000140C59360(void* pCommand);   // 0x0000000140C59360
void sub_0000000140C59390(int nArg);   // 0x0000000140C59390

struct Object_140234E80;
struct CommandEntry_140C3C750;
void sub_00000001401EF550(CommandEntry_140C3C750* pEntry);   // 0x00000001401EF550

// A chat command's name (a string with a 64-byte buffer) and the function that runs it.
struct CommandEntry_140C3C750
{
    char aName[0x58];               // 0x00
    CommandHandler_140C3C750 pfnHandler;   // 0x58

    __forceinline CommandEntry_140C3C750(const char* szName, CommandHandler_140C3C750 pfn)
    {
        sub_0000000140237890((String_140035890*)aName, szName);
        pfnHandler = pfn;
    }
    __forceinline ~CommandEntry_140C3C750() { sub_00000001401EF550(this); }
};

struct Table;
struct ElementRange
{
    const CommandEntry_140C3C750* first;
    const CommandEntry_140C3C750* last;
};
Table* sub_0000000140237D50(Table* self, const ElementRange& input);   // 0x0000000140237D50

struct CommandGroup_140C3C750;
void sub_0000000140235BD0(CommandGroup_140C3C750* pGroup, const String_140035890* pPath);   // 0x0000000140235BD0

// Hash table: bucket count, buckets, element count and maximum load factor.
struct HashTable_140C5AD80
{
    unsigned long long nBuckets;    // 0x00
    void** ppBuckets;               // 0x08
    unsigned long long nCount;      // 0x10
    float flMaxLoad;                // 0x18

    __forceinline HashTable_140C5AD80() 
    {
        nBuckets = 8;
        nCount = 0;
        ppBuckets = nullptr;
        flMaxLoad = 1.0f;
    }
};

// String with a 64-byte buffer of its own.
struct FixedString_140C5AD80
{
    char* pData;                    // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x40];             // 0x18

    __forceinline FixedString_140C5AD80()
    {
        pData = aBuffer;
        nLength = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000003Full;
    }
};

struct View_140C5AD80
{
    const void* pData;              // 0x00
    unsigned long long nCount;      // 0x08

    __forceinline View_140C5AD80() { nCount = 0; pData = nullptr; }
};

struct Array_140C5AD80
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    __forceinline Array_140C5AD80() : pData(nullptr), nCount(0), nCapacity(0) {}
};

struct CommandGroup_140C3C750;
void sub_0000000140234E80(Object_140234E80* pThis);   // 0x0000000140234E80

struct CommandGroup_140C3C750
{
    void* pVtbl;                    // 0x00
    HashTable_140C5AD80 tHandlers;  // 0x08
    HashTable_140C5AD80 tNames;     // 0x28
    bool bLoaded;                   // 0x48
    FixedString_140C5AD80 sName;    // 0x50
    FixedString_140C5AD80 sText;    // 0xA8
    Array_140C5AD80 t100;           // 0x100
    int n118; int n11C; int n120; int n124;
    Array_140C5AD80 t128;           // 0x128

    __forceinline CommandGroup_140C3C750(void* pVtable) : bLoaded(false), n118(0), n11C(0), n120(0), n124(0) { pVtbl = pVtable; }
    __forceinline ~CommandGroup_140C3C750() { sub_0000000140234E80((Object_140234E80*)this); }

    __forceinline void Register(std::initializer_list<CommandEntry_140C3C750> tEntries)
    {
        sub_0000000140237D50((Table*)&tHandlers, (const ElementRange&)tEntries);
    }
    void LoadFriends();
    void LoadTime();
    void LoadLadder();
    void LoadUberdiablo();
    void LoadDesecrated();
};

extern const char g_000000014178F8E8[34];   // 0x000000014178F8E8
extern const char g_0000000141790108[31];   // 0x0000000141790108
extern const char g_0000000141790148[33];   // 0x0000000141790148
extern const char g_000000014178F2E8[37];   // 0x000000014178F2E8
extern const char g_0000000141790170[37];   // 0x0000000141790170

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadFriends()
{
    Register({
        { "List", &sub_0000000140C3F740 },
        { "Add", &sub_0000000140C3FB10 },
        { "Remove", &sub_0000000140C3FC40 },
        { "Msg", &sub_0000000140C3FF30 },
        { "InviteReceivedList", &sub_0000000140C40380 },
        { "InviteSentList", &sub_0000000140C40610 },
        { "InviteAccept", (CommandHandler_140C3C750)&sub_0000000140C408A0 },
        { "InviteReject", (CommandHandler_140C3C750)&sub_0000000140C40B30 },
        { "InviteSentRevoke", (CommandHandler_140C3C750)&sub_0000000140C40DC0 },
    });
    Path_140C3C750 tPath(g_000000014178F8E8);   // "data/global/commands/friends.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadTime()
{
    Register({
        { "Time", &sub_0000000140C58D90 },
    });
    Path_140C3C750 tPath(g_0000000141790108);   // "data/global/commands/time.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadLadder()
{
    Register({
        { "Ladder", &sub_0000000140C59100 },
    });
    Path_140C3C750 tPath(g_0000000141790148);   // "data/global/commands/ladder.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadUberdiablo()
{
    Register({
        { "UberDiablo", &sub_0000000140C3D3B0 },
    });
    Path_140C3C750 tPath(g_000000014178F2E8);   // "data/global/commands/uberdiablo.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadDesecrated()
{
    Register({
        { "Desecrated", (CommandHandler_140C3C750)&sub_0000000140C59330 },
        { "DesecratedOnline", (CommandHandler_140C3C750)&sub_0000000140C59360 },
        { "DesecratedOffline", (CommandHandler_140C3C750)&sub_0000000140C59390 },
    });
    Path_140C3C750 tPath(g_0000000141790170);   // "data/global/commands/desecrated.json"
    sub_0000000140235BD0(this, &tPath);
}

extern char g_000000014178C8B8[];   // 0x000000014178C8B8
extern char g_000000014178C758[];   // 0x000000014178C758
extern char g_000000014178C798[];   // 0x000000014178C798
extern char g_000000014178C868[];   // 0x000000014178C868
extern char g_000000014178C8A8[];   // 0x000000014178C8A8

// Bit 0 of the first word set: a heap pointer (1 alone is empty); clear: the function object lives in the slot itself.
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
    __forceinline void Clear()
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Session_140C0C4E0;
struct PayloadInfo_14008F8C0;
struct Message_140C0F220;
// A function object behind the interface that slots call; its vtable is at 0x000000014178C6F8.
extern void* g_000000014178C6F8[];   // 0x000000014178C6F8
void sub_0000000140C0F220();   // 0x0000000140C0F220

// std::bind(&handler, pSession, _1): the arguments are laid out last one first.
struct Placeholder_140C0C4E0 {};
struct Bound_140C0C4E0
{
    alignas(8) Placeholder_140C0C4E0 tFirst;   // 0x00
    Session_140C0C4E0* pSession;               // 0x08
};
struct Binder_140C0C4E0
{
    void (*pfn)();                  // 0x00
    Bound_140C0C4E0 tBound;         // 0x08

    __forceinline Binder_140C0C4E0(void (*p)(), Session_140C0C4E0* pOwner) : pfn(p) { tBound.pSession = pOwner; }
    __forceinline Binder_140C0C4E0(const Binder_140C0C4E0& other) : pfn(other.pfn), tBound(other.tBound) {}
};
struct Callable_140C0C4E0
{
    void* pVtbl;                    // 0x00
    Binder_140C0C4E0 tFunction;     // 0x08
    __forceinline Callable_140C0C4E0(const Binder_140C0C4E0& t) : tFunction(t) { pVtbl = g_000000014178C6F8; }
};
struct Payload_140C0C4E0
{
    unsigned long long nValue;
    char aStorage[0x20];

    __forceinline Payload_140C0C4E0() {}
    __forceinline Payload_140C0C4E0(Binder_140C0C4E0 tFunction) { new (this) Callable_140C0C4E0(tFunction); }
    __forceinline ~Payload_140C0C4E0() { ((Slot_14008F8C0*)this)->Clear(); }
};
struct FunctionStorage;
struct Owner_1410EB6D0
{
    FunctionStorage* sub_00000001410EB6D0(FunctionStorage* pOut, Slot_14008F8C0& tCallback);   // 0x00000001410EB6D0
};

struct Session_140C0C4E0
{
    char aUnknown00[0x2AF8];
    HashMap_140C0FD50* pServices;   // 0x2AF8

    __forceinline void Subscribe()
    {
        if (pServices)
        {
            Owner_1410EB6D0* pEvents = (Owner_1410EB6D0*)sub_0000000140C0FD50(pServices);
            Payload_140C0C4E0 tCallback(Binder_140C0C4E0(&sub_0000000140C0F220, this));
            Payload_140C0C4E0 tRemove;
            pEvents->sub_00000001410EB6D0((FunctionStorage*)&tRemove, *(Slot_14008F8C0*)&tCallback);
        }
    }
};
void sub_0000000140C3D4D0();   // 0x0000000140C3D4D0
void sub_0000000140C3BC60();   // 0x0000000140C3BC60

// Subscribes the session to its service's events and registers every group of chat commands.
// 0x0000000140C0C4E0
void sub_0000000140C0C4E0(Session_140C0C4E0* pSession)
{
    pSession->Subscribe();
    CommandGroup_140C3C750 tFriends(g_000000014178C8B8);
    tFriends.LoadFriends();
    sub_0000000140C3D4D0();
    sub_0000000140C3BC60();
    CommandGroup_140C3C750 tTime(g_000000014178C758);
    tTime.LoadTime();
    CommandGroup_140C3C750 tLadder(g_000000014178C798);
    tLadder.LoadLadder();
    CommandGroup_140C3C750 tUberdiablo(g_000000014178C868);
    tUberdiablo.LoadUberdiablo();
    CommandGroup_140C3C750 tDesecrated(g_000000014178C8A8);
    tDesecrated.LoadDesecrated();
}
