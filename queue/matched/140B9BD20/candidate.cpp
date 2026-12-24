void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
inline const char* Localize_140B9BD20(const StringView_1401A9400& tName)
{
    return (const char*)sub_0000000140477D70(&tName);
}
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0

// A string with a 256-byte local buffer: the top bit of the capacity marks the local buffer.
struct LocalString_140B9BD20
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[0x100];                // 0x18

    LocalString_140B9BD20()
    {
        pData = aBuffer;
        nCapacity = 0x80000000000000FFULL;
        nSize = 0;
        aBuffer[0] = 0;
    }
    ~LocalString_140B9BD20()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct String_000000014005D040
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10  negative: the local buffer
    char aBuffer[16];                   // 0x18

    String_000000014005D040()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000000FULL;
        pData[0] = 0;
    }
    ~String_000000014005D040()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct ChatMessage_140B9BD20
{
    int nType;                          // 0x00
    String_000000014005D040 sSender;    // 0x08
};

struct Chat_140B97840
{
    void Queue(const ChatMessage_140B9BD20& tMessage, const LocalString_140B9BD20& tText);   // 0x0000000140B97840
};

struct Registry_140B8B7B0
{
    char _unk0x0[0x50BAC0];
    Chat_140B97840 tChat;               // 0x50BAC0
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Speaker_140B9BD20
{
    const char* pText;                  // 0x00
};
struct Stream_140B9BD20
{
    int nKind;                          // 0x00
    char aPad[4];
    const char* pText;                  // 0x08
};

extern void* g_000000014169F918[];   // 0x000000014169F918

struct Handler_140B9BD20
{
    virtual void Destroy(int nFlags);
};
struct Slot_140B9BD20
{
    unsigned long long aWords[6];

    __forceinline void Clear()
    {
        Handler_140B9BD20* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Handler_140B9BD20*>(aWords[0] & ~1ULL)
            : reinterpret_cast<Handler_140B9BD20*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline ~Slot_140B9BD20() { Clear(); }
};

__forceinline void Post_140B9BD20(LocalString_140B9BD20* pText, const StringView_1401A9400& tKey, const char* pArgument)
{
    const char* szFormat = Localize_140B9BD20(tKey);
    sub_0000000140084AD0(pText, szFormat, pArgument);
}
__forceinline void Post_140B9BD20(LocalString_140B9BD20* pText, const StringView_1401A9400& tKey, const char* pArgument, const char* pArgument2)
{
    const char* szFormat = Localize_140B9BD20(tKey);
    sub_0000000140084AD0(pText, szFormat, pArgument, pArgument2);
}

unsigned long long sub_0000000140BECDC0(void* pThis, const Stream_140B9BD20* pStream, const Speaker_140B9BD20* pSpeaker, Slot_140B9BD20* pSlot);   // 0x0000000140BECDC0

struct ClientChatService_140B9BD20
{
    char aPad[0x70D0];
    char tChannels[1];                  // 0x70D0
};

// 0x0000000140B9BD20
void sub_0000000140B9BD20(ClientChatService_140B9BD20* pThis, const Speaker_140B9BD20* pSpeaker, const Stream_140B9BD20* pStream)
{
    switch (pStream->nKind)
    {
    case 1:
    case 2:
        break;
    default:
        sub_0000000140B57020("ClientChatService", 4, "<>", 0, "Cannot kick someone from a non-channel stream.");
        return;
    }
    unsigned long long nResult;
    {
        Slot_140B9BD20 tSlot;
        tSlot.aWords[0] = (unsigned long long)g_000000014169F918;
        nResult = sub_0000000140BECDC0(pThis->tChannels, pStream, pSpeaker, &tSlot);
    }
    if (nResult == 0)
        return;
    LocalString_140B9BD20 sText;
    switch (nResult)
    {
    case 2:
        Post_140B9BD20(&sText, { "D2CommandsResponseNoUser", 0x18 }, pSpeaker->pText);
        break;
    case 3:
        Post_140B9BD20(&sText, { "D2CommandsResponseAmbiguousUser", 0x1f }, pSpeaker->pText);
        break;
    default:
        Post_140B9BD20(&sText, { "D2CommandChannelResponsePlayerKickFailed", 0x28 }, pSpeaker->pText, pStream->pText);
        break;
    }
    if (sText.nSize > 0)
    {
        ChatMessage_140B9BD20 tMessage;
        tMessage.nType = 10;
        sub_0000000140B8B7B0()->tChat.Queue(tMessage, sText);
    }
}
