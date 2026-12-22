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
void sub_0000000140C3CE00();   // 0x0000000140C3CE00
void sub_0000000140C3CE20();   // 0x0000000140C3CE20
void sub_0000000140C3CE40();   // 0x0000000140C3CE40
void sub_0000000140C3CE60();   // 0x0000000140C3CE60
void sub_0000000140C3CE80();   // 0x0000000140C3CE80
void sub_0000000140C3D050();   // 0x0000000140C3D050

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
    void LoadDnd();
    void LoadAway();
    void LoadOnline();
    void LoadOffline();
    void LoadSetavailability();
    void LoadWhoami();
    void LoadWhois();
};

extern const char g_000000014178F258[30];   // 0x000000014178F258
extern const char g_000000014178F280[31];   // 0x000000014178F280
extern const char g_000000014178F2A0[33];   // 0x000000014178F2A0
extern const char g_000000014178F130[34];   // 0x000000014178F130
extern const char g_000000014178F158[42];   // 0x000000014178F158
extern const char g_000000014178F188[33];   // 0x000000014178F188
extern const char g_000000014178F1B8[32];   // 0x000000014178F1B8

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadDnd()
{
    Register({
        { "Dnd", &sub_0000000140C3CE00 },
    });
    Path_140C3C750 tPath(g_000000014178F258);   // "data/global/commands/dnd.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadAway()
{
    Register({
        { "Away", &sub_0000000140C3CE20 },
    });
    Path_140C3C750 tPath(g_000000014178F280);   // "data/global/commands/away.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadOnline()
{
    Register({
        { "Online", &sub_0000000140C3CE40 },
    });
    Path_140C3C750 tPath(g_000000014178F2A0);   // "data/global/commands/online.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadOffline()
{
    Register({
        { "Offline", &sub_0000000140C3CE60 },
    });
    Path_140C3C750 tPath(g_000000014178F130);   // "data/global/commands/offline.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadSetavailability()
{
    Register({
        { "Dnd", &sub_0000000140C3CE00 },
        { "Away", &sub_0000000140C3CE20 },
        { "Online", &sub_0000000140C3CE40 },
        { "Offline", &sub_0000000140C3CE60 },
    });
    Path_140C3C750 tPath(g_000000014178F158);   // "data/global/commands/setavailability.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadWhoami()
{
    Register({
        { "WhoAmI", &sub_0000000140C3CE80 },
    });
    Path_140C3C750 tPath(g_000000014178F188);   // "data/global/commands/whoami.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadWhois()
{
    Register({
        { "WhoIs", &sub_0000000140C3D050 },
    });
    Path_140C3C750 tPath(g_000000014178F1B8);   // "data/global/commands/whois.json"
    sub_0000000140235BD0(this, &tPath);
}

extern char g_000000014178F0C8[];   // 0x000000014178F0C8
extern char g_000000014178F118[];   // 0x000000014178F118
extern char g_000000014178F0F8[];   // 0x000000014178F0F8
extern char g_000000014178F0E8[];   // 0x000000014178F0E8
extern char g_000000014178F108[];   // 0x000000014178F108
extern char g_000000014178F0D8[];   // 0x000000014178F0D8
extern char g_000000014178F0B8[];   // 0x000000014178F0B8

// Registers the presence chat commands: availability and who-is queries.
// 0x0000000140C3BC60
void sub_0000000140C3BC60()
{
    CommandGroup_140C3C750 tDnd(g_000000014178F0C8);
    tDnd.LoadDnd();
    CommandGroup_140C3C750 tAway(g_000000014178F118);
    tAway.LoadAway();
    CommandGroup_140C3C750 tOnline(g_000000014178F0F8);
    tOnline.LoadOnline();
    CommandGroup_140C3C750 tOffline(g_000000014178F0E8);
    tOffline.LoadOffline();
    CommandGroup_140C3C750 tSetavailability(g_000000014178F108);
    tSetavailability.LoadSetavailability();
    CommandGroup_140C3C750 tWhoami(g_000000014178F0D8);
    tWhoami.LoadWhoami();
    CommandGroup_140C3C750 tWhois(g_000000014178F0B8);
    tWhois.LoadWhois();
}
