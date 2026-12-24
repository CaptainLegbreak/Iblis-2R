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

struct CommandGroup_140BC1320
{
    void* pVtbl;                    // 0x00
    char tHandlers[0x18];           // 0x08

    void LoadFriends();
};

extern const char g_00000001416A2238[34];   // 0x00000001416A2238

// Registers the group's commands and reads their description from its JSON file.
// 0x0000000140BC4100
void CommandGroup_140BC1320::LoadFriends()
{
    {
        CommandEntry_140BC1320 aEntries[9] = {
            { "List", &sub_0000000140BC4310 },
            { "Add", &sub_0000000140BC46E0 },
            { "Remove", &sub_0000000140BC4810 },
            { "Msg", &sub_0000000140BC4B00 },
            { "InviteReceivedList", &sub_0000000140BC4F50 },
            { "InviteSentList", &sub_0000000140BC51E0 },
            { "InviteAccept", (CommandHandler_140BC1320)&sub_0000000140BC5470 },
            { "InviteReject", (CommandHandler_140BC1320)&sub_0000000140BC5700 },
            { "InviteSentRevoke", (CommandHandler_140BC1320)&sub_0000000140BC5990 },
        };
        ElementRange tRange = { aEntries, aEntries + 9 };
        sub_00000001401F30A0((Table*)tHandlers, tRange);
    }
    Path_140BC1320 tPath(g_00000001416A2238);   // "data/global/commands/friends.json"
    sub_00000001401F0E80(this, &tPath);
}
