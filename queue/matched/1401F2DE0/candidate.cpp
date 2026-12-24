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

struct Path_1401F2DE0 : String_1400357E0
{
    template <unsigned long long N>
    __forceinline Path_1401F2DE0(const char (&szText)[N])
    {
        sub_000000014005CDB0(this, szText, *szText ? N - 1 : 0);
    }
    __forceinline ~Path_1401F2DE0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};

String_1400357E0* sub_00000001401F2BE0(String_1400357E0* pString, const char* pText);   // 0x00000001401F2BE0

typedef void (*CommandHandler_1401F2DE0)();
void sub_00000001401F2EC0();   // 0x00000001401F2EC0

struct CommandEntry_140BC1320;
void sub_000000014005FB00(CommandEntry_140BC1320* pEntry);   // 0x000000014005FB00

// A chat command's name (a string with a 64-byte buffer) and the function that runs it.
struct CommandEntry_1401F2DE0
{
    char aName[0x58];               // 0x00
    CommandHandler_1401F2DE0 pfnHandler;   // 0x58

    __forceinline CommandEntry_1401F2DE0(const char* szName, CommandHandler_1401F2DE0 pfn)
    {
        sub_00000001401F2BE0((String_1400357E0*)aName, szName);
        pfnHandler = pfn;
    }
    __forceinline ~CommandEntry_1401F2DE0() { sub_000000014005FB00(reinterpret_cast<CommandEntry_140BC1320*>(this)); }
};

struct Table;
struct ElementRange_1401F2DE0
{
    const CommandEntry_1401F2DE0* first;
    const CommandEntry_1401F2DE0* last;
};
struct ElementRange;
Table* sub_00000001401F30A0(Table* self, const ElementRange& input);   // 0x00000001401F30A0

struct CommandGroup_140BC1320;
void sub_00000001401F0E80(CommandGroup_140BC1320* pGroup, const String_1400357E0* pPath);   // 0x00000001401F0E80

struct CommandGroup_1401F2DE0
{
    void* pVtbl;                    // 0x00
    char tHandlers[0x18];           // 0x08
    char unk0x20[0x28];
    bool bLoaded;                   // 0x48

    void Load();
};

extern const char g_0000000141637110[31];   // 0x0000000141637110

// Registers the group's commands and reads their description from its JSON file.
// 0x00000001401F2DE0
void CommandGroup_1401F2DE0::Load()
{
    bLoaded = true;
    {
        CommandEntry_1401F2DE0 aEntries[1] = { { "Help", &sub_00000001401F2EC0 } };
        ElementRange_1401F2DE0 tRange = { aEntries, aEntries + 1 };
        sub_00000001401F30A0((Table*)tHandlers, reinterpret_cast<const ElementRange&>(tRange));
    }
    Path_1401F2DE0 tPath(g_0000000141637110);   // "data/global/commands/help.json"
    sub_00000001401F0E80(reinterpret_cast<CommandGroup_140BC1320*>(this), &tPath);
}
