// iblis: std:c++17
// Tells the player, when the result is success, that the user is no longer ignored.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
};
// LTCG saw that this only writes through its arguments
__declspec(noalias) void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
inline const char* Localize_140C10840(const StringView_1401EB9D0& tName)
{
    return (const char*)sub_00000001404C3C50(&tName);
}
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0

// A string with a 256-byte local buffer: the top bit of the capacity marks the local buffer.
struct LocalString_140C10840
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[0x100];                // 0x18

    LocalString_140C10840()
    {
        pData = aBuffer;
        nCapacity = 0x80000000000000FF;
        nSize = 0;
        aBuffer[0] = 0;
    }
    ~LocalString_140C10840()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct String_000000014005D060
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10  negative: the local buffer
    char aBuffer[16];                   // 0x18

    String_000000014005D060()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000000F;
        pData[0] = 0;
    }
    ~String_000000014005D060()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct ChatMessage_140C10840
{
    int nType;                          // 0x00
    String_000000014005D060 sSender;    // 0x08
};

struct Chat_140C12500
{
    void sub_0000000140C12500(const ChatMessage_140C10840& tMessage, const LocalString_140C10840& tText);   // 0x0000000140C12500
};

struct Registry_140C062C0
{
    char _unk0x0[0x50BAC0];
    Chat_140C12500 tChat;               // 0x50BAC0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// 0x0000000140C10840
void sub_0000000140C10840(void* pUnused, const int& nResult, const unsigned long long& nValue)
{
    if (nResult == 0)
    {
        const unsigned long long nArgument = *(const volatile unsigned long long*)&nValue;
        LocalString_140C10840 sText;
        const char* szFormat = Localize_140C10840({ "strUserHasBeenUnignored", 0x17 });
        sub_000000014005EDE0(&sText, szFormat, nArgument);
        if (sText.nSize > 0)
        {
            ChatMessage_140C10840 tMessage;
            tMessage.nType = 10;
            sub_0000000140C062C0()->tChat.sub_0000000140C12500(tMessage, sText);
        }
    }
}
