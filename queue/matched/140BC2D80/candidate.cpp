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

    void LoadOption();
};

extern const char g_00000001416A1EA0[33];   // 0x00000001416A1EA0

// Registers the group's commands and reads their description from its JSON file.
// 0x0000000140BC2D80
void CommandGroup_140BC1320::LoadOption()
{
    {
        CommandEntry_140BC1320 aEntries[8] = {
            { "IgnoreNotifications", &sub_0000000140BC3700 },
            { "UnignoreNotifications", &sub_0000000140BC3840 },
            { "IgnoreWhisper", &sub_0000000140BC3980 },
            { "UnignoreWhisper", &sub_0000000140BC3AC0 },
            { "IgnorePrivate", &sub_0000000140BC3C00 },
            { "UnignorePrivate", &sub_0000000140BC3D40 },
            { "IgnorePublic", &sub_0000000140BC3E80 },
            { "UnignorePublic", &sub_0000000140BC3FC0 },
        };
        ElementRange tRange = { aEntries, aEntries + 8 };
        sub_00000001401F30A0((Table*)tHandlers, tRange);
    }
    Path_140BC1320 tPath(g_00000001416A1EA0);   // "data/global/commands/option.json"
    sub_00000001401F0E80(this, &tPath);
}
