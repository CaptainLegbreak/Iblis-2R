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
struct String_140BE0CF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_140BE0CF0() : pData(aInline), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline String_140BE0CF0(const char* p)
    {
        sub_000000014005CDB0((String_1400357E0*)this, p, *p ? strlen(p) : 0);
    }
    __forceinline ~String_140BE0CF0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The same string where its owner tests the capacity's sign.
struct Field_140BE0FC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline Field_140BE0FC0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~Field_140BE0FC0()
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

struct Message_140BE0FC0
{
    int nKind;                              // 0x00
    Field_140BE0FC0 tText;                  // 0x08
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
__forceinline void PostString_140BE0FC0(const String_140BE0CF0& tText)
{
    if (tText.nSize > 0)
    {
        Message_140BE0FC0 tMessage;
        tMessage.nKind = 10;
        ((Owner_140B97840*)((char*)sub_0000000140B8B7B0() + 0x50B810))->Queue(*(const Key_140B97840*)((Key_140B97840*)&tMessage), *(const TextView_140B97840*)((TextView_140B97840*)&tText));
    }
}


struct Invite_140BE0FC0 { char aData[0x60]; };
struct Array_140BE2580;
void sub_0000000140BE2580(Array_140BE2580* pArray);   // 0x0000000140BE2580

struct Array_140B9BB20
{
    Invite_140BE0FC0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Array_140B9BB20() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline ~Array_140B9BB20() { sub_0000000140BE2580((Array_140BE2580*)this); }
};
struct Command_140BE0CF0;
struct Table_140B9BB20
{
    void sub_0000000140B9BB20(Array_140B9BB20* pOut);   // 0x0000000140B9BB20
};
struct Owner_140B9BCB0;
void sub_0000000140B9BCB0(Owner_140B9BCB0* pChannels, void* pInvite);   // 0x0000000140B9BCB0
bool sub_00000001401F1C10(Command_140BE0CF0* pCommand, String_140BE0CF0* pText, int nIndex, bool bLast);   // 0x00000001401F1C10
long sub_00000001414F3AE8(const char* pText, char** ppEnd, int nBase);   // 0x00000001414F3AE8

__forceinline const char* Localize(const StringView_1401A9400& tKey) { return (const char*)sub_0000000140477D70(&tKey); }
__forceinline void Say(const StringView_1401A9400& tKey)
{
    String_140BE0CF0 tText(Localize(tKey));
    PostString_140BE0FC0(tText);
}
// Accepts the invite with the number typed, or the only one there is.
__forceinline void Accept(Command_140BE0CF0* pCommand, String_140BE0CF0& tIndex, Array_140B9BB20& tInvites, unsigned long long nInvites)
{
    if (sub_00000001401F1C10(pCommand, &tIndex, 0, true))
    {
        unsigned int nIndex = sub_00000001414F3AE8(tIndex.pData, nullptr, 10);
        if (nIndex < nInvites)
        {
            Owner_140B9BCB0* pChannels = (Owner_140B9BCB0*)((char*)sub_0000000140B8B7B0() + 0x50B810);
            sub_0000000140B9BCB0(pChannels, &tInvites.pData[nIndex]);
        }
        else
            Say("D2CommandChannelResponseCantFindInvite");
    }
    else if (nInvites == 1)
        sub_0000000140B9BCB0((Owner_140B9BCB0*)((char*)sub_0000000140B8B7B0() + 0x50B810), tInvites.pData);
}
// The chat command that accepts a channel invite; says so when there is none.
struct Command_140BE0FC0;

// 0x0000000140BE0FC0
void sub_0000000140BE0FC0(Command_140BE0FC0* pCommandArg)
{
    Command_140BE0CF0* pCommand = (Command_140BE0CF0*)pCommandArg;
    Array_140B9BB20 tInvites;
    ((Table_140B9BB20*)((char*)sub_0000000140B8B7B0() + 0x50B810))->sub_0000000140B9BB20(&tInvites);
    unsigned long long nInvites = tInvites.nSize;
    if (nInvites != 0)
    {
        String_140BE0CF0 tIndex;
        Accept(pCommand, tIndex, tInvites, nInvites);
    }
    else
        Say("D2CommandChannelResponseNoReceivedInvites");
}
