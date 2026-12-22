#include <initializer_list>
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
void sub_0000000140C5B540();   // 0x0000000140C5B540
void sub_0000000140C5B900();   // 0x0000000140C5B900
void sub_0000000140C5BBB0();   // 0x0000000140C5BBB0
void sub_0000000140C5BED0();   // 0x0000000140C5BED0
struct Command_140C5C0F0;
void sub_0000000140C5C0F0(Command_140C5C0F0* pCommand);   // 0x0000000140C5C0F0
struct Command_140C5C3C0;
void sub_0000000140C5C3C0(Command_140C5C3C0* pCommand);   // 0x0000000140C5C3C0
void sub_0000000140C5C690();   // 0x0000000140C5C690
void sub_0000000140C5C8B0();   // 0x0000000140C5C8B0
void sub_0000000140C5CAD0();   // 0x0000000140C5CAD0
void sub_0000000140C5CEF0();   // 0x0000000140C5CEF0
void sub_0000000140C5D350();   // 0x0000000140C5D350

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
    void LoadChannel();
    void LoadWho();
};

extern const char g_00000001417903A0[34];   // 0x00000001417903A0
extern const char g_0000000141790568[30];   // 0x0000000141790568

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadChannel()
{
    Register({
        { "Join", &sub_0000000140C5B540 },
        { "Leave", &sub_0000000140C5B900 },
        { "Private", &sub_0000000140C5BBB0 },
        { "Invite", &sub_0000000140C5BED0 },
        { "Accept", (CommandHandler_140C3C750)&sub_0000000140C5C0F0 },
        { "Reject", (CommandHandler_140C3C750)&sub_0000000140C5C3C0 },
        { "Kick", &sub_0000000140C5C690 },
        { "Designate", &sub_0000000140C5C8B0 },
        { "Resign", &sub_0000000140C5B900 },
        { "List", &sub_0000000140C5CAD0 },
        { "InviteReceivedList", &sub_0000000140C5CEF0 },
    });
    Path_140C3C750 tPath(g_00000001417903A0);   // "data/global/commands/channel.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadWho()
{
    Register({
        { "Who", &sub_0000000140C5D350 },
    });
    Path_140C3C750 tPath(g_0000000141790568);   // "data/global/commands/who.json"
    sub_0000000140235BD0(this, &tPath);
}

extern char g_0000000141790678[];   // 0x0000000141790678
extern char g_0000000141790688[];   // 0x0000000141790688

// Registers the channel and who chat commands.
// 0x0000000140C5AD80
void sub_0000000140C5AD80()
{
    CommandGroup_140C3C750 tChannel(g_0000000141790678);
    tChannel.LoadChannel();
    CommandGroup_140C3C750 tWho(g_0000000141790688);
    tWho.LoadWho();
}
