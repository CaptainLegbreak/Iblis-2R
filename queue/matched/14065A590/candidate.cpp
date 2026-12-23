struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

struct StringView_14008DAA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

String_140035890* sub_000000014008DAA0(String_140035890* pString, const StringView_14008DAA0* pSource);   // 0x000000014008DAA0
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
void* sub_000000014065E330();   // 0x000000014065E330

// A string with a 64-byte inline buffer.
struct String64_14065A590
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: top bit set = storage not owned
    char aBuffer[0x40];                     // 0x18
};

struct Message_14065A590
{
    StringView_14008DAA0 tText;             // 0x00
    char pad010[0x218 - 0x10];
    int nChannel;                           // 0x218
};

struct Channel_140C04390;
void sub_0000000140C04390(Channel_140C04390* pThis, void* pOut);   // 0x0000000140C04390

struct Settings_14065E330
{
    char pad00000[0xC3AF0];
    bool bC3AF0;                            // 0xC3AF0
};

struct Chat_14065A590
{
    char pad000[0x200];
    int nMode;                              // 0x200
};

// Builds a chat line from a message: the text, with "[channel] " in front for channels 1 to 4 when the chat
// mode is 1 or 2 or the setting at 0xC3AF0 is on.
// 0x000000014065A590
String_140035890* sub_000000014065A590(Chat_14065A590* pChat, String_140035890* pLine, Message_14065A590* pMessage)
{
    sub_000000014008DAA0(pLine, &pMessage->tText);
    if ((unsigned int)(pMessage->nChannel - 1) <= 3)
    {
        if ((unsigned int)(pChat->nMode - 1) <= 1 || ((Settings_14065E330*)sub_000000014065E330())->bC3AF0)
        {
            String64_14065A590 tName;
            tName.pData = tName.aBuffer;
            tName.nSize = 0;
            tName.nCapacity = 0x800000000000003Full;
            tName.aBuffer[0] = 0;
            sub_0000000140C04390((Channel_140C04390*)&pMessage->nChannel, (void*)&tName);
            sub_000000014005EDE0(pLine, "[%s] %s", tName.pData, pMessage->tText.pData);
            if (!(tName.nCapacity & 0x8000000000000000ull))
            {
                char* p = tName.pData;
                sub_0000000140BB4BD0()->Free(p);
            }
        }
    }
    return pLine;
}
