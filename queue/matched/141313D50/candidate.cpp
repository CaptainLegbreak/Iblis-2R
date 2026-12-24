// The keep-alive message's text: when asked and when the server has a state source, the state's number, mixed with the
// CRC-64 of the message's source name, goes into the message first.
struct IStateSource_141313D50
{
    virtual void Slot0();
    virtual unsigned long long GetState();
};

// A callable kept in place, or on the heap behind a pointer whose lowest bit is set.
struct StateSource_141313D50
{
    unsigned long long nBits;               // 0x00

    bool OnHeap() const { return (nBits & 1) != 0; }
    IStateSource_141313D50* Get()
    {
        if (OnHeap())
            return reinterpret_cast<IStateSource_141313D50*>(nBits & ~1ull);
        return reinterpret_cast<IStateSource_141313D50*>(this);
    }
};

struct String_1400357E0;
struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

struct Msg_0000000141310620
{
    unsigned char aPad00[0x30];             // 0x00
    unsigned int nHasBits;                  // 0x30
    unsigned int nPad34;                    // 0x34
    ProtoString_14132B2C0* pStr;            // 0x38
    unsigned long long n40;                 // 0x40
    unsigned long long nChecksum;           // 0x48

    void SetChecksum(unsigned long long n) { nChecksum = n; nHasBits |= 0x10; }
    String_1400357E0 Serialize();
    ProtoString_14132B2C0* MutableStr();   // 0x0000000141310620
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const String_1400357E0& t);
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    void Clear() { pData[0] = 0; nSize = 0; }
};

bool sub_0000000140A04420(Msg_0000000141310620* pMessage, String_1400357E0* pText);   // 0x0000000140A04420
extern const unsigned long long g_00000001415FF920[256];   // 0x00000001415FF920

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

static inline unsigned long long Crc64_141313D50(const String_140C2E2D0& tText)
{
    unsigned long long nCrc = 0;
    for (unsigned long long i = 0; i < tText.nSize; ++i)
        nCrc = g_00000001415FF920[(unsigned char)nCrc ^ (unsigned long long)(unsigned char)tText.pData[i]] ^ (nCrc >> 8);
    return nCrc;
}

inline String_1400357E0 Msg_0000000141310620::Serialize()
{
    String_1400357E0 sText;
    if (!sub_0000000140A04420(this, &sText))
        sText.Clear();
    return sText;
}

struct Server_141313D50
{
    char unk0x00[0x50];
    StateSource_141313D50 tSource;          // 0x50

    String_1400357E0 sub_0000000141313D50(bool bState, Msg_0000000141310620* pMessage);
};

// 0x0000000141313D50
String_1400357E0 Server_141313D50::sub_0000000141313D50(bool bState, Msg_0000000141310620* pMessage)
{
    if (bState && tSource.Get())
    {
        unsigned long long nState = tSource.Get()->GetState();
        const ProtoString_14132B2C0& sName = *pMessage->MutableStr();
        const String_140C2E2D0 tName = {sName.pData, sName.nSize};
        pMessage->SetChecksum(nState ^ Crc64_141313D50(tName));
        // non-original: an empty loop, which leaves no code; the image aligns the code after this block the way the
        // compiler does behind a loop that it has removed
        for (int nNone = 0; nNone < 0; ++nNone) {}
    }
    return pMessage->Serialize();
}
