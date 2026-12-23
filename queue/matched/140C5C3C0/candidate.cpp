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
struct String_140C5C0F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_140C5C0F0() : pData(aInline), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline String_140C5C0F0(const char* p)
    {
        sub_000000014005CDA0((String_140035890*)this, p, *p ? strlen(p) : 0);
    }
    __forceinline ~String_140C5C0F0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The same string where its owner tests the capacity's sign.
struct Field_140C5C3C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline Field_140C5C3C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~Field_140C5C3C0()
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

struct Message_140C5C3C0
{
    int nKind;                              // 0x00
    Field_140C5C3C0 tText;                  // 0x08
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
__forceinline void PostString_140C5C3C0(const String_140C5C0F0& tText)
{
    if (tText.nSize > 0)
    {
        Message_140C5C3C0 tMessage;
        tMessage.nKind = 10;
        ((Owner_140C12500*)((char*)sub_0000000140C062C0() + 0x50BAC0))->Queue(*(const Key_140C12500*)((Key_140C12500*)&tMessage), *(const TextView_140C12500*)((TextView_140C12500*)&tText));
    }
}


struct Invite_140C5C3C0 { char aData[0x60]; };
struct Array_140C5D980;
void sub_0000000140C5D980(Array_140C5D980* pArray);   // 0x0000000140C5D980

struct Array_140C167F0
{
    Invite_140C5C3C0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Array_140C167F0() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline ~Array_140C167F0() { sub_0000000140C5D980((Array_140C5D980*)this); }
};
struct Command_140C5C0F0;
struct Table_140C167F0
{
    void sub_0000000140C167F0(Array_140C167F0* pOut);   // 0x0000000140C167F0
};
struct Owner_140C16980;
void sub_0000000140C16980(Owner_140C16980* pChannels, void* pInvite);   // 0x0000000140C16980
bool sub_0000000140236960(Command_140C5C0F0* pCommand, String_140C5C0F0* pText, int nIndex, bool bLast);   // 0x0000000140236960
long sub_0000000141582208(const char* pText, char** ppEnd, int nBase);   // 0x0000000141582208

__forceinline const char* Localize(const StringView_1401EB9D0& tKey) { return (const char*)sub_00000001404C3C50(&tKey); }
__forceinline void Say(const StringView_1401EB9D0& tKey)
{
    String_140C5C0F0 tText(Localize(tKey));
    PostString_140C5C3C0(tText);
}
// Accepts the invite with the number typed, or the only one there is.
__forceinline void Accept(Command_140C5C0F0* pCommand, String_140C5C0F0& tIndex, Array_140C167F0& tInvites, unsigned long long nInvites)
{
    if (sub_0000000140236960(pCommand, &tIndex, 0, true))
    {
        unsigned int nIndex = sub_0000000141582208(tIndex.pData, nullptr, 10);
        if (nIndex < nInvites)
        {
            Owner_140C16980* pChannels = (Owner_140C16980*)((char*)sub_0000000140C062C0() + 0x50BAC0);
            sub_0000000140C16980(pChannels, &tInvites.pData[nIndex]);
        }
        else
            Say("D2CommandChannelResponseCantFindInvite");
    }
    else if (nInvites == 1)
        sub_0000000140C16980((Owner_140C16980*)((char*)sub_0000000140C062C0() + 0x50BAC0), tInvites.pData);
}
// The chat command that accepts a channel invite; says so when there is none.
struct Command_140C5C3C0;

// 0x0000000140C5C3C0
void sub_0000000140C5C3C0(Command_140C5C3C0* pCommandArg)
{
    Command_140C5C0F0* pCommand = (Command_140C5C0F0*)pCommandArg;
    Array_140C167F0 tInvites;
    ((Table_140C167F0*)((char*)sub_0000000140C062C0() + 0x50BAC0))->sub_0000000140C167F0(&tInvites);
    unsigned long long nInvites = tInvites.nSize;
    if (nInvites != 0)
    {
        String_140C5C0F0 tIndex;
        Accept(pCommand, tIndex, tInvites, nInvites);
    }
    else
        Say("D2CommandChannelResponseNoReceivedInvites");
}
