// The keep-alive message's text: when asked and when the server has a state source, the state's number, mixed with the
// CRC-64 of the message's source name, goes into the message first.
struct IStateSource_1413A2BC0
{
    virtual void Slot0();
    virtual unsigned long long GetState();
};

// A callable kept in place, or on the heap behind a pointer whose lowest bit is set.
struct StateSource_1413A2BC0
{
    unsigned long long nBits;               // 0x00

    bool OnHeap() const { return (nBits & 1) != 0; }
    IStateSource_1413A2BC0* Get()
    {
        if (OnHeap())
            return reinterpret_cast<IStateSource_1413A2BC0*>(nBits & ~1ull);
        return reinterpret_cast<IStateSource_1413A2BC0*>(this);
    }
};

struct String_140035890;
struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

struct Msg_000000014139F480
{
    unsigned char aPad00[0x30];             // 0x00
    unsigned int nHasBits;                  // 0x30
    unsigned int nPad34;                    // 0x34
    ProtoString_1413B9650* pStr;            // 0x38
    unsigned long long n40;                 // 0x40
    unsigned long long nChecksum;           // 0x48

    void SetChecksum(unsigned long long n) { nChecksum = n; nHasBits |= 0x10; }
    String_140035890 Serialize();
    ProtoString_1413B9650* MutableStr();   // 0x000000014139F480
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const String_140035890& t);
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    void Clear() { pData[0] = 0; nSize = 0; }
};

bool sub_0000000140A7E1B0(Msg_000000014139F480* pMessage, String_140035890* pText);   // 0x0000000140A7E1B0
extern const unsigned long long g_00000001416EB840[256];   // 0x00000001416EB840

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

static inline unsigned long long Crc64_1413A2BC0(const String_140CA9E50& tText)
{
    unsigned long long nCrc = 0;
    for (unsigned long long i = 0; i < tText.nSize; ++i)
        nCrc = g_00000001416EB840[(unsigned char)nCrc ^ (unsigned long long)(unsigned char)tText.pData[i]] ^ (nCrc >> 8);
    return nCrc;
}

inline String_140035890 Msg_000000014139F480::Serialize()
{
    String_140035890 sText;
    if (!sub_0000000140A7E1B0(this, &sText))
        sText.Clear();
    return sText;
}

struct Server_1413A2BC0
{
    char unk0x00[0x50];
    StateSource_1413A2BC0 tSource;          // 0x50

    String_140035890 sub_00000001413A2BC0(bool bState, Msg_000000014139F480* pMessage);
};

// 0x00000001413A2BC0
String_140035890 Server_1413A2BC0::sub_00000001413A2BC0(bool bState, Msg_000000014139F480* pMessage)
{
    if (bState && tSource.Get())
    {
        unsigned long long nState = tSource.Get()->GetState();
        const ProtoString_1413B9650& sName = *pMessage->MutableStr();
        const String_140CA9E50 tName = {sName.pData, sName.nSize};
        pMessage->SetChecksum(nState ^ Crc64_1413A2BC0(tName));
        // non-original: an empty loop, which leaves no code; the image aligns the code after this block the way the
        // compiler does behind a loop that it has removed
        for (int nNone = 0; nNone < 0; ++nNone) {}
    }
    return pMessage->Serialize();
}
