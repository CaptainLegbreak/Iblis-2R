struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014170DFC0[];   // 0x000000014170DFC0
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct String_1400844F0;
struct Map_1400844F0;
String_1400844F0* sub_00000001400844F0(Map_1400844F0* pMap, const String_140C2E2D0* pKey);   // 0x00000001400844F0

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_1412AC040
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412AC040()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_1412AC040()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_1412AC040
{
    const void* pVtbl;                      // 0x00
    LiteString_1412AC040 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34

    Message_1412AC040() : pVtbl((const char*)g_000000014170DFC0)
    {
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    ~Message_1412AC040() { pVtbl = (const char*)g_000000014170DFC0; }
};
struct Reply_1412AC040
{
    virtual void Slot0();
    virtual void Send(void** ppResult, Message_1412AC040* pMessage);
};
struct ReplyRef_1412AC040
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Reply_1412AC040* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Reply_1412AC040*>(nTagged & ~1ull);
        return reinterpret_cast<Reply_1412AC040*>(const_cast<ReplyRef_1412AC040*>(this));
    }
};
struct Store_1412AC040
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Save(void* pMap, int n);
};
struct Listener_1412AC040
{
    virtual void Slot0();
    virtual void Changed(const char* pKey);
};
struct Settings_1412AC040
{
    char unk0x00[0x20];
    Store_1412AC040* pStore;               // 0x20
    Listener_1412AC040 tListener;          // 0x28
    char unk0x30[0x60 - 0x30];
    char aMap[0x20];                        // 0x58
};
struct Request_1412AC040
{
    char unk0x00[0x38];
    const String_140C2E2D0* pKey;           // 0x38
    const String_140C2E2D0* pValue;         // 0x40
};

// Sets one value of the settings, saves them and answers with an empty message.
// 0x00000001412AC040
void sub_00000001412AC040(Settings_1412AC040* pSettings, const Request_1412AC040& tRequest, const ReplyRef_1412AC040& tReply)
{
    const String_140C2E2D0& tValue = *tRequest.pValue;
    reinterpret_cast<String_1400357E0*>(sub_00000001400844F0(reinterpret_cast<Map_1400844F0*>(pSettings->aMap), tRequest.pKey))->assign(tValue.pData, tValue.nSize);
    pSettings->pStore->Save(pSettings->aMap, 0);
    pSettings->tListener.Changed(tRequest.pKey->pData);
    Message_1412AC040 tMessage;
    void* pResult = nullptr;
    tReply.Get()->Send(&pResult, &tMessage);
}
