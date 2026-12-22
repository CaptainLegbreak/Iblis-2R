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

struct CommandGroup_140C3C750
{
    void* pVtbl;                    // 0x00
    char tHandlers[0x18];           // 0x08

    void LoadChannel();
};

extern const char g_00000001417903A0[34];   // 0x00000001417903A0

// Registers the group's commands and reads their description from its JSON file.
// 0x0000000140C5B210
void CommandGroup_140C3C750::LoadChannel()
{
    {
        CommandEntry_140C3C750 aEntries[11] = {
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
        };
        ElementRange tRange = { aEntries, aEntries + 11 };
        sub_0000000140237D50((Table*)tHandlers, tRange);
    }
    Path_140C3C750 tPath(g_00000001417903A0);   // "data/global/commands/channel.json"
    sub_0000000140235BD0(this, &tPath);
}
