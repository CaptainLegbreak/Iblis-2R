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

struct Path_140237A90 : String_140035890
{
    template <unsigned long long N>
    __forceinline Path_140237A90(const char (&szText)[N])
    {
        sub_000000014005CDA0(this, szText, *szText ? N - 1 : 0);
    }
    __forceinline ~Path_140237A90()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

String_140035890* sub_0000000140237890(String_140035890* pString, const char* pText);   // 0x0000000140237890

typedef void (*CommandHandler_140237A90)();
void sub_0000000140237B70();   // 0x0000000140237B70

struct CommandEntry_140C3C750;
void sub_00000001401EF550(CommandEntry_140C3C750* pEntry);   // 0x00000001401EF550

// A chat command's name (a string with a 64-byte buffer) and the function that runs it.
struct CommandEntry_140237A90
{
    char aName[0x58];               // 0x00
    CommandHandler_140237A90 pfnHandler;   // 0x58

    __forceinline CommandEntry_140237A90(const char* szName, CommandHandler_140237A90 pfn)
    {
        sub_0000000140237890((String_140035890*)aName, szName);
        pfnHandler = pfn;
    }
    __forceinline ~CommandEntry_140237A90() { sub_00000001401EF550(reinterpret_cast<CommandEntry_140C3C750*>(this)); }
};

struct Table;
struct ElementRange_140237A90
{
    const CommandEntry_140237A90* first;
    const CommandEntry_140237A90* last;
};
struct ElementRange;
Table* sub_0000000140237D50(Table* self, const ElementRange& input);   // 0x0000000140237D50

struct CommandGroup_140C3C750;
void sub_0000000140235BD0(CommandGroup_140C3C750* pGroup, const String_140035890* pPath);   // 0x0000000140235BD0

struct CommandGroup_140237A90
{
    void* pVtbl;                    // 0x00
    char tHandlers[0x18];           // 0x08
    char unk0x20[0x28];
    bool bLoaded;                   // 0x48

    void Load();
};

extern const char g_0000000141723320[31];   // 0x0000000141723320

// Registers the group's commands and reads their description from its JSON file.
// 0x0000000140237A90
void CommandGroup_140237A90::Load()
{
    bLoaded = true;
    {
        CommandEntry_140237A90 aEntries[1] = { { "Help", &sub_0000000140237B70 } };
        ElementRange_140237A90 tRange = { aEntries, aEntries + 1 };
        sub_0000000140237D50((Table*)tHandlers, reinterpret_cast<const ElementRange&>(tRange));
    }
    Path_140237A90 tPath(g_0000000141723320);   // "data/global/commands/help.json"
    sub_0000000140235BD0(reinterpret_cast<CommandGroup_140C3C750*>(this), &tPath);
}
