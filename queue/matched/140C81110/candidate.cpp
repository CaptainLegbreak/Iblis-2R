struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140C81110
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_140C81110() : pData(aInline), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline String_140C81110(const char* p)
    {
        sub_000000014005CDA0((String_140035890*)this, p, *p ? strlen(p) : 0);
    }
    __forceinline ~String_140C81110()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The same string where its owner tests the capacity's sign.
struct Field_140C81110
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline Field_140C81110()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~Field_140C81110()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0(const char* p) : pData(p), nSize(*(const volatile char*)p ? strlen(p) : 0) {}
};

struct Message_140C81110
{
    int nKind;                              // 0x00
    Field_140C81110 tText;                  // 0x08
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
struct Key_140C12500;
struct TextView_140C12500;
struct Owner_140C12500
{
    void Queue(const Key_140C12500& tKey, const TextView_140C12500& tText);   // 0x0000000140C12500
};
__forceinline void PostString_140C81110(const String_140C81110& tText)
{
    if (tText.nSize > 0)
    {
        Message_140C81110 tMessage;
        tMessage.nKind = 10;
        ((Owner_140C12500*)((char*)sub_0000000140C062C0() + 0x50BAC0))->Queue(*(const Key_140C12500*)((Key_140C12500*)&tMessage), *(const TextView_140C12500*)((TextView_140C12500*)&tText));
    }
}


struct Command_140C81110;
bool sub_0000000140236960(Command_140C81110* pCommand, String_140C81110* pText, unsigned long long nIndex, bool bLast);   // 0x0000000140236960
// iblis: differs the index comes in as a full register here
bool sub_0000000140C81270(String_140C81110* pName, void* pResult);   // 0x0000000140C81270

__forceinline const char* Localize(const StringView_1401EB9D0& tKey) { return (const char*)sub_00000001404C3C50(&tKey); }
__forceinline void Say(const StringView_1401EB9D0& tKey)
{
    String_140C81110 tText(Localize(tKey));
    PostString_140C81110(tText);
}


// Reads the player name a friends command needs and looks it up; says so and fails when there is none.
// 0x0000000140C81110
bool sub_0000000140C81110(Command_140C81110* pCommand, String_140C81110* pName, void* pResult, unsigned long long nIndex)
{
    bool bResult = false;
    if (sub_0000000140236960(pCommand, pName, nIndex, true))
        bResult = sub_0000000140C81270(pName, pResult);
    else
        Say("D2CommandsFriendsResponsePlayerNameExpected");
    return bResult;
}
