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
void sub_0000000140C3EB30();   // 0x0000000140C3EB30
void sub_0000000140C3EC70();   // 0x0000000140C3EC70
void sub_0000000140C3EDB0();   // 0x0000000140C3EDB0
void sub_0000000140C3EEF0();   // 0x0000000140C3EEF0
void sub_0000000140C3F030();   // 0x0000000140C3F030
void sub_0000000140C3F170();   // 0x0000000140C3F170
void sub_0000000140C3F2B0();   // 0x0000000140C3F2B0
void sub_0000000140C3F3F0();   // 0x0000000140C3F3F0
void sub_0000000140C3E9C0();   // 0x0000000140C3E9C0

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
    void LoadOption();
    void LoadD2notify();
    void LoadIgnorewhisper();
    void LoadUnignorewhisper();
    void LoadIgnoreprivate();
    void LoadUnignoreprivate();
    void LoadIgnorepublic();
    void LoadUnignorepublic();
};

extern const char g_000000014178F618[33];   // 0x000000014178F618
extern const char g_000000014178F320[35];   // 0x000000014178F320
extern const char g_000000014178F358[40];   // 0x000000014178F358
extern const char g_000000014178F380[42];   // 0x000000014178F380
extern const char g_000000014178F3B0[40];   // 0x000000014178F3B0
extern const char g_000000014178F3D8[42];   // 0x000000014178F3D8
extern const char g_000000014178F408[39];   // 0x000000014178F408
extern const char g_000000014178F430[41];   // 0x000000014178F430

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadOption()
{
    Register({
        { "IgnoreNotifications", &sub_0000000140C3EB30 },
        { "UnignoreNotifications", &sub_0000000140C3EC70 },
        { "IgnoreWhisper", &sub_0000000140C3EDB0 },
        { "UnignoreWhisper", &sub_0000000140C3EEF0 },
        { "IgnorePrivate", &sub_0000000140C3F030 },
        { "UnignorePrivate", &sub_0000000140C3F170 },
        { "IgnorePublic", &sub_0000000140C3F2B0 },
        { "UnignorePublic", &sub_0000000140C3F3F0 },
    });
    Path_140C3C750 tPath(g_000000014178F618);   // "data/global/commands/option.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadD2notify()
{
    Register({
        { "NotifyToggle", &sub_0000000140C3E9C0 },
    });
    Path_140C3C750 tPath(g_000000014178F320);   // "data/global/commands/d2notify.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadIgnorewhisper()
{
    Register({
        { "IgnoreWhisper", &sub_0000000140C3EDB0 },
    });
    Path_140C3C750 tPath(g_000000014178F358);   // "data/global/commands/ignorewhisper.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadUnignorewhisper()
{
    Register({
        { "UnignoreWhisper", &sub_0000000140C3EEF0 },
    });
    Path_140C3C750 tPath(g_000000014178F380);   // "data/global/commands/unignorewhisper.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadIgnoreprivate()
{
    Register({
        { "IgnorePrivate", &sub_0000000140C3F030 },
    });
    Path_140C3C750 tPath(g_000000014178F3B0);   // "data/global/commands/ignoreprivate.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadUnignoreprivate()
{
    Register({
        { "UnignorePrivate", &sub_0000000140C3F170 },
    });
    Path_140C3C750 tPath(g_000000014178F3D8);   // "data/global/commands/unignoreprivate.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadIgnorepublic()
{
    Register({
        { "IgnorePublic", &sub_0000000140C3F2B0 },
    });
    Path_140C3C750 tPath(g_000000014178F408);   // "data/global/commands/ignorepublic.json"
    sub_0000000140235BD0(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadUnignorepublic()
{
    Register({
        { "UnignorePublic", &sub_0000000140C3F3F0 },
    });
    Path_140C3C750 tPath(g_000000014178F430);   // "data/global/commands/unignorepublic.json"
    sub_0000000140235BD0(this, &tPath);
}

extern char g_000000014178F670[];   // 0x000000014178F670
extern char g_000000014178F680[];   // 0x000000014178F680
extern char g_000000014178F690[];   // 0x000000014178F690
extern char g_000000014178F650[];   // 0x000000014178F650
extern char g_000000014178F6A0[];   // 0x000000014178F6A0
extern char g_000000014178F640[];   // 0x000000014178F640
extern char g_000000014178F6B0[];   // 0x000000014178F6B0
extern char g_000000014178F660[];   // 0x000000014178F660

// Registers the option, notification and ignore chat commands.
// 0x0000000140C3D4D0
void sub_0000000140C3D4D0()
{
    CommandGroup_140C3C750 tOption(g_000000014178F670);
    tOption.LoadOption();
    CommandGroup_140C3C750 tD2notify(g_000000014178F680);
    tD2notify.LoadD2notify();
    CommandGroup_140C3C750 tIgnorewhisper(g_000000014178F690);
    tIgnorewhisper.LoadIgnorewhisper();
    CommandGroup_140C3C750 tUnignorewhisper(g_000000014178F650);
    tUnignorewhisper.LoadUnignorewhisper();
    CommandGroup_140C3C750 tIgnoreprivate(g_000000014178F6A0);
    tIgnoreprivate.LoadIgnoreprivate();
    CommandGroup_140C3C750 tUnignoreprivate(g_000000014178F640);
    tUnignoreprivate.LoadUnignoreprivate();
    CommandGroup_140C3C750 tIgnorepublic(g_000000014178F6B0);
    tIgnorepublic.LoadIgnorepublic();
    CommandGroup_140C3C750 tUnignorepublic(g_000000014178F660);
    tUnignorepublic.LoadUnignorepublic();
}
