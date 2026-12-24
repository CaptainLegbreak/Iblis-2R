// iblis: std:c++17
#include <string.h>
// Formats the localized text for setting the presence (done, or not possible) with the presence's own localized name and, when it is not empty, posts it to the manager's chat as a type 10 message.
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
inline const char* Localize_140C10B50(const StringView_1401EB9D0& tName)
{
    return (const char*)sub_00000001404C3C50(&tName);
}
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0

// A string with a 256-byte local buffer: the top bit of the capacity marks the local buffer.
struct LocalString_140C10B50
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[0x100];                // 0x18

    LocalString_140C10B50()
    {
        pData = aBuffer;
        nCapacity = 0x80000000000000FF;
        nSize = 0;
        aBuffer[0] = 0;
    }
    ~LocalString_140C10B50()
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

struct ChatMessage_140C10B50
{
    int nType;                          // 0x00
    String_000000014005D060 sSender;    // 0x08
};

struct Chat_140C12500
{
    void Queue(const ChatMessage_140C10B50& tMessage, const LocalString_140C10B50& tText);   // 0x0000000140C12500
};

struct Registry_140C062C0
{
    char _unk0x0[0x50BAC0];
    Chat_140C12500 tChat;               // 0x50BAC0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

extern const char* const g_00000001416B0B90[4];   // 0x00000001416B0B90

struct Command_140C10B50
{
    char pad00[8];
    int nPresence;                      // 0x08
};

inline const char* LocalizeText_140C10B50(const char* sz)
{
    StringView_1401EB9D0 tName;
    tName.pData = sz;
    const unsigned long long nLength = *sz ? strlen(sz) : 0;
    tName.nSize = nLength;
    return Localize_140C10B50(tName);
}
// 0x0000000140C10B50
void sub_0000000140C10B50(const Command_140C10B50* pCommand, const int& nResult)
{
    if ((unsigned int)pCommand->nPresence > 3)
        return;
    const bool bDone = nResult == 0;
    const char* const szPresence = g_00000001416B0B90[pCommand->nPresence];
    LocalString_140C10B50 sText;
    const char* szName;
    const char* szFormat;
    if (bDone)
    {
        szName = LocalizeText_140C10B50(szPresence);
        szFormat = Localize_140C10B50({ "D2CommandsResponseSetPresenceSuccess", 0x24 });
    }
    else
    {
        szName = LocalizeText_140C10B50(szPresence);
        szFormat = Localize_140C10B50({ "D2CommandsResponseSetPresenceFailed", 0x23 });
    }
    sub_000000014005EDE0(&sText, szFormat, szName);
    if (sText.nSize > 0)
    {
        ChatMessage_140C10B50 tMessage;
        tMessage.nType = 10;
        sub_0000000140C062C0()->tChat.Queue(tMessage, sText);
    }
}
