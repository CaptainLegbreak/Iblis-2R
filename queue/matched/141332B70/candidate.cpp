struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417FB418[];   // 0x00000001417FB418
struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct String_140095090;
struct Map_140095090;
String_140095090* sub_0000000140095090(Map_140095090* pMap, const String_140CA9E50* pKey);   // 0x0000000140095090

// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_141332B70
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141332B70()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_141332B70()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_141332B70
{
    const void* pVtbl;                      // 0x00
    LiteString_141332B70 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34

    Message_141332B70() : pVtbl((const char*)g_00000001417FB418)
    {
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    ~Message_141332B70() { pVtbl = (const char*)g_00000001417FB418; }
};
struct Reply_141332B70
{
    virtual void Slot0();
    virtual void Send(void** ppResult, Message_141332B70* pMessage);
};
struct ReplyRef_141332B70
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Reply_141332B70* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Reply_141332B70*>(nTagged & ~1ull);
        return reinterpret_cast<Reply_141332B70*>(const_cast<ReplyRef_141332B70*>(this));
    }
};
struct Store_141332B70
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Save(void* pMap, int n);
};
struct Listener_141332B70
{
    virtual void Slot0();
    virtual void Changed(const char* pKey);
};
struct Settings_141332B70
{
    char unk0x00[0x20];
    Store_141332B70* pStore;               // 0x20
    Listener_141332B70 tListener;          // 0x28
    char unk0x30[0x58 - 0x30];
    char aMap[0x20];                        // 0x58
};
struct Request_141332B70
{
    char unk0x00[0x38];
    const String_140CA9E50* pKey;           // 0x38
    const String_140CA9E50* pValue;         // 0x40
};

// Sets one value of the settings, saves them and answers with an empty message.
// 0x0000000141332B70
void sub_0000000141332B70(Settings_141332B70* pSettings, const Request_141332B70& tRequest, const ReplyRef_141332B70& tReply)
{
    const String_140CA9E50& tValue = *tRequest.pValue;
    reinterpret_cast<String_140035890*>(sub_0000000140095090(reinterpret_cast<Map_140095090*>(pSettings->aMap), tRequest.pKey))->assign(tValue.pData, tValue.nSize);
    pSettings->pStore->Save(pSettings->aMap, 0);
    pSettings->tListener.Changed(tRequest.pKey->pData);
    Message_141332B70 tMessage;
    void* pResult = nullptr;
    tReply.Get()->Send(&pResult, &tMessage);
}
