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
void sub_0000000140BC3700();   // 0x0000000140BC3700
void sub_0000000140BC3840();   // 0x0000000140BC3840
void sub_0000000140BC3980();   // 0x0000000140BC3980
void sub_0000000140BC3AC0();   // 0x0000000140BC3AC0
void sub_0000000140BC3C00();   // 0x0000000140BC3C00
void sub_0000000140BC3D40();   // 0x0000000140BC3D40
void sub_0000000140BC3E80();   // 0x0000000140BC3E80
void sub_0000000140BC3FC0();   // 0x0000000140BC3FC0
void sub_0000000140BC3590();   // 0x0000000140BC3590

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
    void LoadOption();
    void LoadD2notify();
    void LoadIgnorewhisper();
    void LoadUnignorewhisper();
    void LoadIgnoreprivate();
    void LoadUnignoreprivate();
    void LoadIgnorepublic();
    void LoadUnignorepublic();
};

extern const char g_00000001416A1EA0[33];   // 0x00000001416A1EA0
extern const char g_00000001416A1F70[35];   // 0x00000001416A1F70
extern const char g_00000001416A1F18[40];   // 0x00000001416A1F18
extern const char g_00000001416A1F40[42];   // 0x00000001416A1F40
extern const char g_00000001416A2040[40];   // 0x00000001416A2040
extern const char g_00000001416A2068[42];   // 0x00000001416A2068
extern const char g_00000001416A1FE8[39];   // 0x00000001416A1FE8
extern const char g_00000001416A2010[41];   // 0x00000001416A2010

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadOption()
{
    Register({
        { "IgnoreNotifications", &sub_0000000140BC3700 },
        { "UnignoreNotifications", &sub_0000000140BC3840 },
        { "IgnoreWhisper", &sub_0000000140BC3980 },
        { "UnignoreWhisper", &sub_0000000140BC3AC0 },
        { "IgnorePrivate", &sub_0000000140BC3C00 },
        { "UnignorePrivate", &sub_0000000140BC3D40 },
        { "IgnorePublic", &sub_0000000140BC3E80 },
        { "UnignorePublic", &sub_0000000140BC3FC0 },
    });
    Path_140BC1320 tPath(g_00000001416A1EA0);   // "data/global/commands/option.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadD2notify()
{
    Register({
        { "NotifyToggle", &sub_0000000140BC3590 },
    });
    Path_140BC1320 tPath(g_00000001416A1F70);   // "data/global/commands/d2notify.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadIgnorewhisper()
{
    Register({
        { "IgnoreWhisper", &sub_0000000140BC3980 },
    });
    Path_140BC1320 tPath(g_00000001416A1F18);   // "data/global/commands/ignorewhisper.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadUnignorewhisper()
{
    Register({
        { "UnignoreWhisper", &sub_0000000140BC3AC0 },
    });
    Path_140BC1320 tPath(g_00000001416A1F40);   // "data/global/commands/unignorewhisper.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadIgnoreprivate()
{
    Register({
        { "IgnorePrivate", &sub_0000000140BC3C00 },
    });
    Path_140BC1320 tPath(g_00000001416A2040);   // "data/global/commands/ignoreprivate.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadUnignoreprivate()
{
    Register({
        { "UnignorePrivate", &sub_0000000140BC3D40 },
    });
    Path_140BC1320 tPath(g_00000001416A2068);   // "data/global/commands/unignoreprivate.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadIgnorepublic()
{
    Register({
        { "IgnorePublic", &sub_0000000140BC3E80 },
    });
    Path_140BC1320 tPath(g_00000001416A1FE8);   // "data/global/commands/ignorepublic.json"
    sub_00000001401F0E80(this, &tPath);
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadUnignorepublic()
{
    Register({
        { "UnignorePublic", &sub_0000000140BC3FC0 },
    });
    Path_140BC1320 tPath(g_00000001416A2010);   // "data/global/commands/unignorepublic.json"
    sub_00000001401F0E80(this, &tPath);
}

extern char g_00000001416A20C8[];   // 0x00000001416A20C8
extern char g_00000001416A20D8[];   // 0x00000001416A20D8
extern char g_00000001416A20E8[];   // 0x00000001416A20E8
extern char g_00000001416A20B8[];   // 0x00000001416A20B8
extern char g_00000001416A20F8[];   // 0x00000001416A20F8
extern char g_00000001416A2098[];   // 0x00000001416A2098
extern char g_00000001416A2108[];   // 0x00000001416A2108
extern char g_00000001416A20A8[];   // 0x00000001416A20A8

// Registers the option, notification and ignore chat commands.
// 0x0000000140BC20A0
void sub_0000000140BC20A0()
{
    CommandGroup_140BC1320 tOption(g_00000001416A20C8);
    tOption.LoadOption();
    CommandGroup_140BC1320 tD2notify(g_00000001416A20D8);
    tD2notify.LoadD2notify();
    CommandGroup_140BC1320 tIgnorewhisper(g_00000001416A20E8);
    tIgnorewhisper.LoadIgnorewhisper();
    CommandGroup_140BC1320 tUnignorewhisper(g_00000001416A20B8);
    tUnignorewhisper.LoadUnignorewhisper();
    CommandGroup_140BC1320 tIgnoreprivate(g_00000001416A20F8);
    tIgnoreprivate.LoadIgnoreprivate();
    CommandGroup_140BC1320 tUnignoreprivate(g_00000001416A2098);
    tUnignoreprivate.LoadUnignoreprivate();
    CommandGroup_140BC1320 tIgnorepublic(g_00000001416A2108);
    tIgnorepublic.LoadIgnorepublic();
    CommandGroup_140BC1320 tUnignorepublic(g_00000001416A20A8);
    tUnignorepublic.LoadUnignorepublic();
}
