#include <initializer_list>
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
void sub_0000000140BC19D0();   // 0x0000000140BC19D0
void sub_0000000140BC19F0();   // 0x0000000140BC19F0
void sub_0000000140BC1A10();   // 0x0000000140BC1A10
void sub_0000000140BC1A30();   // 0x0000000140BC1A30
void sub_0000000140BC1A50();   // 0x0000000140BC1A50
void sub_0000000140BC1C20();   // 0x0000000140BC1C20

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
    void LoadDnd();
    void LoadAway();
    void LoadOnline();
    void LoadOffline();
    void LoadSetavailability();
    void LoadWhoami();
    void LoadWhois();
};

extern const char g_00000001416A1C48[30];   // 0x00000001416A1C48
extern const char g_00000001416A1C90[31];   // 0x00000001416A1C90
extern const char g_00000001416A1C68[33];   // 0x00000001416A1C68
extern const char g_00000001416A1BA0[34];   // 0x00000001416A1BA0
extern const char g_00000001416A1BF8[42];   // 0x00000001416A1BF8
extern const char g_00000001416A1BD0[33];   // 0x00000001416A1BD0
extern const char g_00000001416A1B10[32];   // 0x00000001416A1B10

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadDnd()
{
    Register({
        { "Dnd", &sub_0000000140BC19D0 },
    });
    Path_140BC1320 tPath(g_00000001416A1C48);   // "data/global/commands/dnd.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadAway()
{
    Register({
        { "Away", &sub_0000000140BC19F0 },
    });
    Path_140BC1320 tPath(g_00000001416A1C90);   // "data/global/commands/away.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadOnline()
{
    Register({
        { "Online", &sub_0000000140BC1A10 },
    });
    Path_140BC1320 tPath(g_00000001416A1C68);   // "data/global/commands/online.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadOffline()
{
    Register({
        { "Offline", &sub_0000000140BC1A30 },
    });
    Path_140BC1320 tPath(g_00000001416A1BA0);   // "data/global/commands/offline.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadSetavailability()
{
    Register({
        { "Dnd", &sub_0000000140BC19D0 },
        { "Away", &sub_0000000140BC19F0 },
        { "Online", &sub_0000000140BC1A10 },
        { "Offline", &sub_0000000140BC1A30 },
    });
    Path_140BC1320 tPath(g_00000001416A1BF8);   // "data/global/commands/setavailability.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadWhoami()
{
    Register({
        { "WhoAmI", &sub_0000000140BC1A50 },
    });
    Path_140BC1320 tPath(g_00000001416A1BD0);   // "data/global/commands/whoami.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadWhois()
{
    Register({
        { "WhoIs", &sub_0000000140BC1C20 },
    });
    Path_140BC1320 tPath(g_00000001416A1B10);   // "data/global/commands/whois.json"
    sub_00000001401F0E80(this, &tPath);
}

extern char g_00000001416A1CE0[];   // 0x00000001416A1CE0
extern char g_00000001416A1D20[];   // 0x00000001416A1D20
extern char g_00000001416A1D10[];   // 0x00000001416A1D10
extern char g_00000001416A1D00[];   // 0x00000001416A1D00
extern char g_00000001416A1D30[];   // 0x00000001416A1D30
extern char g_00000001416A1CF0[];   // 0x00000001416A1CF0
extern char g_00000001416A1CD0[];   // 0x00000001416A1CD0

// Registers the presence chat commands: availability and who-is queries.
// 0x0000000140BC0830
void sub_0000000140BC0830()
{
    CommandGroup_140BC1320 tDnd(g_00000001416A1CE0);
    tDnd.LoadDnd();
    CommandGroup_140BC1320 tAway(g_00000001416A1D20);
    tAway.LoadAway();
    CommandGroup_140BC1320 tOnline(g_00000001416A1D10);
    tOnline.LoadOnline();
    CommandGroup_140BC1320 tOffline(g_00000001416A1D00);
    tOffline.LoadOffline();
    CommandGroup_140BC1320 tSetavailability(g_00000001416A1D30);
    tSetavailability.LoadSetavailability();
    CommandGroup_140BC1320 tWhoami(g_00000001416A1CF0);
    tWhoami.LoadWhoami();
    CommandGroup_140BC1320 tWhois(g_00000001416A1CD0);
    tWhois.LoadWhois();
}
