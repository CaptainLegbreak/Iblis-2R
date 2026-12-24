struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern const char g_00000001418071D0[];   // 0x00000001418071D0

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_1413D3950
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413D3950()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_1413D3950
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_1413D3950()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0xA8 bytes.
struct Message_1413D3950
{
    const void* pVtbl;                      // 0x00
    LiteString_1413D3950 tUnknownFields;    // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* p38;             // 0x38
    ProtoString_1413B9650* p40;             // 0x40
    Repeated_1413D3950 tRepeated48;         // 0x48
    ProtoString_1413B9650* p60;             // 0x60
    Repeated_1413D3950 tRepeated68;         // 0x68
    long long n80;                          // 0x80
    ProtoString_1413B9650* p88;             // 0x88
    int n90;                                // 0x90
    bool b94;                               // 0x94
    ProtoString_1413B9650* p98;             // 0x98
    int nA0;                                // 0xA0

    Message_1413D3950()
        : pVtbl(g_00000001418071D0)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p38 = pEmpty;
        p40 = pEmpty;
        p60 = pEmpty;
        n80 = 0;
        p88 = pEmpty;
        n90 = 0;
        b94 = false;
        p98 = pEmpty;
        nA0 = 0;
    }
};

// Message constructor.
// 0x00000001413D3950
Message_1413D3950* sub_00000001413D3950(Message_1413D3950* pThis)
{
    pThis->pVtbl = g_00000001418071D0;
    pThis->tUnknownFields.nSize = 0;
    pThis->tUnknownFields.pData = pThis->tUnknownFields.aBuffer;
    pThis->tUnknownFields.nCapacity = 0x800000000000000full;
    pThis->tUnknownFields.pData[0] = 0;
    pThis->tRepeated48.pElements = 0;
    pThis->tRepeated48.n08 = 0;
    pThis->tRepeated48.n0C = 0;
    pThis->tRepeated48.n10 = 0;
    pThis->tRepeated68.pElements = 0;
    pThis->tRepeated68.n08 = 0;
    pThis->tRepeated68.n0C = 0;
    pThis->tRepeated68.n10 = 0;
    pThis->SharedCtor();
    return pThis;
}
