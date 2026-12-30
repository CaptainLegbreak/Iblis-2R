struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_1401F2EC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_1401F2EC0()
    {
        nSize = 0;
        pData = aInline;
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline String_1401F2EC0(const char* p)
    {
        sub_000000014005CDB0((String_1400357E0*)this, p, *p ? strlen(p) : 0);
    }
    __forceinline ~String_1401F2EC0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The same string where its owner tests the capacity's sign.
struct Field_1401F2EC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline Field_1401F2EC0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~Field_1401F2EC0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

extern const char g_00000001416370E8[15];   // 0x00000001416370E8
extern const char g_00000001416370F8[19];   // 0x00000001416370F8
struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    template<unsigned long long N> StringView_0000000140077380(const char (&p)[N]) : pData(p), nSize(*p ? N - 1 : 0) {}
};

struct Message_1401F2EC0
{
    int nKind;                              // 0x00
    Field_1401F2EC0 tText;                  // 0x08
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70
struct Key_140B97840;
struct TextView_140B97840;
struct Owner_140B97840
{
    void Queue(const Key_140B97840& tKey, const TextView_140B97840& tText);   // 0x0000000140B97840
};
__forceinline void PostString_1401F2EC0(const String_1401F2EC0& tText)
{
    if (tText.nSize > 0)
    {
        Message_1401F2EC0 tMessage;
        tMessage.nKind = 10;
        ((Owner_140B97840*)((char*)sub_0000000140B8B7B0() + 0x50B810))->Queue(*(const Key_140B97840*)((Key_140B97840*)&tMessage), *(const TextView_140B97840*)((TextView_140B97840*)&tText));
    }
}

struct Command_1401F2EC0;
bool sub_00000001401F1C10(Command_1401F2EC0* pCommand, String_1401F2EC0* pText, void* const* ppAfter, bool bLast);   // 0x00000001401F1C10
// iblis: differs what is third here goes by its address

__forceinline const char* Localize(const StringView_0000000140077380& tKey) { return StrGetStringByKey(tKey); }
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
struct Holder1401F0060;
Holder1401F0060* sub_00000001401F0060();   // 0x00000001401F0060
bool sub_00000001401F0550(Holder1401F0060* pHolder, const String_1400357E0* pText, bool bHelp);   // 0x00000001401F0550
// iblis: differs the text is the string object of this unit

__forceinline bool GetArgument(Command_1401F2EC0* pCommand, String_1401F2EC0* pText)
{
    void* pAfter = nullptr;
    return sub_00000001401F1C10(pCommand, pText, &pAfter, true);
}


// The help command: help for the command that is named after it, or the help text of all commands.
// 0x00000001401F2EC0
void sub_00000001401F2EC0(Command_1401F2EC0* pCommand)
{
    String_1401F2EC0 tName;
    if (GetArgument(pCommand, &tName))
    {
        String_1401F2EC0 tCommand(reinterpret_cast<const char*>(pCommand));
        Holder1401F0060* const pHolder = sub_00000001401F0060();
        sub_00000001401F0550(pHolder, reinterpret_cast<const String_1400357E0*>(&tCommand), true);
    }
    else
    {
        String_1401F2EC0 tText;
        const char* szTitle;
        const char* szFormat;
        {
            StringView_0000000140077380 tKey(g_00000001416370E8);
            szTitle = Localize(tKey);
            tKey = StringView_0000000140077380(g_00000001416370F8);
            szFormat = Localize(tKey);
        }
        sub_0000000140084AD0(&tText, szFormat, szTitle);
        PostString_1401F2EC0(tText);
    }
}
