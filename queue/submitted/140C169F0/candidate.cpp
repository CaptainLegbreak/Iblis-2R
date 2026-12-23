void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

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
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
inline const char* Localize_140C169F0(const StringView_1401EB9D0& tName)
{
    return (const char*)sub_00000001404C3C50(&tName);
}
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0

// A string with a 256-byte local buffer: the top bit of the capacity marks the local buffer.
struct LocalString_140C169F0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[0x100];                // 0x18

    LocalString_140C169F0()
    {
        pData = aBuffer;
        nCapacity = 0x80000000000000FFULL;
        nSize = 0;
        aBuffer[0] = 0;
    }
    ~LocalString_140C169F0()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
        {
            char* pMemory = pData;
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
        nCapacity = (long long)0x800000000000000FULL;
        pData[0] = 0;
    }
    ~String_000000014005D060()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct ChatMessage_140C169F0
{
    int nType;                          // 0x00
    String_000000014005D060 sSender;    // 0x08
};

struct Chat_140C12500
{
    void Queue(const ChatMessage_140C169F0& tMessage, const LocalString_140C169F0& tText);   // 0x0000000140C12500
};

struct Registry_140C062C0
{
    char _unk0x0[0x50BAC0];
    Chat_140C12500 tChat;               // 0x50BAC0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Speaker_140C169F0
{
    const char* pText;                  // 0x00
};
struct Stream_140C169F0
{
    int nKind;                          // 0x00
    char aPad[4];
    const char* pText;                  // 0x08
};

extern void* g_000000014178C988[];   // 0x000000014178C988

struct Handler_140C169F0
{
    virtual void Destroy(int nFlags);
};
struct Slot_140C169F0
{
    unsigned long long aWords[6];

    __forceinline void Clear()
    {
        Handler_140C169F0* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Handler_140C169F0*>(aWords[0] & ~1ULL)
            : reinterpret_cast<Handler_140C169F0*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline ~Slot_140C169F0() { Clear(); }
};

__forceinline void Post_140C169F0(LocalString_140C169F0* pText, const StringView_1401EB9D0& tKey, const char* pArgument)
{
    const char* szFormat = Localize_140C169F0(tKey);
    sub_000000014005EDE0(pText, szFormat, pArgument);
}
__forceinline void Post_140C169F0(LocalString_140C169F0* pText, const StringView_1401EB9D0& tKey, const char* pArgument, const char* pArgument2)
{
    const char* szFormat = Localize_140C169F0(tKey);
    sub_000000014005EDE0(pText, szFormat, pArgument, pArgument2);
}

unsigned long long sub_0000000140C681D0(void* pThis, const Stream_140C169F0* pStream, const Speaker_140C169F0* pSpeaker, Slot_140C169F0* pSlot);   // 0x0000000140C681D0

struct ClientChatService_140C169F0
{
    char aPad[0x70D0];
    char tChannels[1];                  // 0x70D0
};

// 0x0000000140C169F0
void sub_0000000140C169F0(ClientChatService_140C169F0* pThis, const Speaker_140C169F0* pSpeaker, const Stream_140C169F0* pStream)
{
    switch (pStream->nKind)
    {
    case 1:
    case 2:
        break;
    default:
        sub_0000000140BD1C10("ClientChatService", 4, "<>", 0, "Cannot kick someone from a non-channel stream.");
        return;
    }
    unsigned long long nResult;
    {
        Slot_140C169F0 tSlot;
        tSlot.aWords[0] = (unsigned long long)g_000000014178C988;
        nResult = sub_0000000140C681D0(pThis->tChannels, pStream, pSpeaker, &tSlot);
    }
    if (nResult == 0)
        return;
    LocalString_140C169F0 sText;
    switch (nResult)
    {
    case 2:
        Post_140C169F0(&sText, { "D2CommandsResponseNoUser", 0x18 }, pSpeaker->pText);
        break;
    case 3:
        Post_140C169F0(&sText, { "D2CommandsResponseAmbiguousUser", 0x1f }, pSpeaker->pText);
        break;
    default:
        Post_140C169F0(&sText, { "D2CommandChannelResponsePlayerKickFailed", 0x28 }, pSpeaker->pText, pStream->pText);
        break;
    }
    if (sText.nSize > 0)
    {
        ChatMessage_140C169F0 tMessage;
        tMessage.nType = 10;
        sub_0000000140C062C0()->tChat.Queue(tMessage, sText);
    }
}
