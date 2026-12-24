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
struct String_140C057E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_140C057E0() : pData(aInline), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline String_140C057E0(const char* p)
    {
        sub_000000014005CDB0((String_1400357E0*)this, p, *p ? strlen(p) : 0);
    }
    __forceinline ~String_140C057E0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The same string where its owner tests the capacity's sign.
struct Field_140C057E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline Field_140C057E0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~Field_140C057E0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400(const char* p) : pData(p), nSize(*(const volatile char*)p ? strlen(p) : 0) {}
};

struct Message_140C057E0
{
    int nKind;                              // 0x00
    Field_140C057E0 tText;                  // 0x08
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct Key_140B97840;
struct TextView_140B97840;
struct Owner_140B97840
{
    void Queue(const Key_140B97840& tKey, const TextView_140B97840& tText);   // 0x0000000140B97840
};
__forceinline void PostString_140C057E0(const String_140C057E0& tText)
{
    if (tText.nSize > 0)
    {
        Message_140C057E0 tMessage;
        tMessage.nKind = 10;
        ((Owner_140B97840*)((char*)sub_0000000140B8B7B0() + 0x50B810))->Queue(*(const Key_140B97840*)((Key_140B97840*)&tMessage), *(const TextView_140B97840*)((TextView_140B97840*)&tText));
    }
}


struct Command_140C057E0;
bool sub_00000001401F1C10(Command_140C057E0* pCommand, String_140C057E0* pText, unsigned long long nIndex, bool bLast);   // 0x00000001401F1C10
// iblis: differs the index comes in as a full register here
bool sub_0000000140C05940(String_140C057E0* pName, void* pResult);   // 0x0000000140C05940

__forceinline const char* Localize(const StringView_1401A9400& tKey) { return (const char*)sub_0000000140477D70(&tKey); }
__forceinline void Say(const StringView_1401A9400& tKey)
{
    String_140C057E0 tText(Localize(tKey));
    PostString_140C057E0(tText);
}


// Reads the player name a friends command needs and looks it up; says so and fails when there is none.
// 0x0000000140C057E0
bool sub_0000000140C057E0(Command_140C057E0* pCommand, String_140C057E0* pName, void* pResult, unsigned long long nIndex)
{
    bool bResult = false;
    if (sub_00000001401F1C10(pCommand, pName, nIndex, true))
        bResult = sub_0000000140C05940(pName, pResult);
    else
        Say("D2CommandsFriendsResponsePlayerNameExpected");
    return bResult;
}
