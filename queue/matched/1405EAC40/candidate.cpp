struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

struct StringView_14007E3B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

String_1400357E0* sub_000000014007E3B0(String_1400357E0* pString, const StringView_14007E3B0* pSource);   // 0x000000014007E3B0
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
void* sub_00000001405EE970();   // 0x00000001405EE970

// A string with a 64-byte inline buffer.
struct String64_1405EAC40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: top bit set = storage not owned
    char aBuffer[0x40];                     // 0x18
};

struct Message_1405EAC40
{
    StringView_14007E3B0 tText;             // 0x00
    char pad010[0x218 - 0x10];
    int nChannel;                           // 0x218
};

struct Channel_140B89910;
void sub_0000000140B89910(Channel_140B89910* pThis, void* pOut);   // 0x0000000140B89910

struct Settings_1405EE970
{
    char pad00000[0xC3AF0];
    bool bC3AF0;                            // 0xC3AF0
};

struct Chat_1405EAC40
{
    char pad000[0x200];
    int nMode;                              // 0x200
};

// Builds a chat line from a message: the text, with "[channel] " in front for channels 1 to 4 when the chat
// mode is 1 or 2 or the setting at 0xC3AF0 is on.
// 0x00000001405EAC40
String_1400357E0* sub_00000001405EAC40(Chat_1405EAC40* pChat, String_1400357E0* pLine, Message_1405EAC40* pMessage)
{
    sub_000000014007E3B0(pLine, &pMessage->tText);
    if ((unsigned int)(pMessage->nChannel - 1) <= 3)
    {
        if ((unsigned int)(pChat->nMode - 1) <= 1 || ((Settings_1405EE970*)sub_00000001405EE970())->bC3AF0)
        {
            String64_1405EAC40 tName;
            tName.pData = tName.aBuffer;
            tName.nSize = 0;
            tName.nCapacity = 0x800000000000003Full;
            tName.aBuffer[0] = 0;
            sub_0000000140B89910((Channel_140B89910*)&pMessage->nChannel, (void*)&tName);
            sub_0000000140084AD0(pLine, "[%s] %s", tName.pData, pMessage->tText.pData);
            if (!(tName.nCapacity & 0x8000000000000000ull))
            {
                char* p = tName.pData;
                sub_0000000140B3AC60()->Free(p);
            }
        }
    }
    return pLine;
}
