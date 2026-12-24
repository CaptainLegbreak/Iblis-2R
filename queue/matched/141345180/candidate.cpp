struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern const char g_000000014171A088[];   // 0x000000014171A088

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_141345180
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141345180()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_141345180
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_141345180()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0xA8 bytes.
struct Message_141345180
{
    const void* pVtbl;                      // 0x00
    LiteString_141345180 tUnknownFields;    // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* p38;             // 0x38
    ProtoString_14132B2C0* p40;             // 0x40
    Repeated_141345180 tRepeated48;         // 0x48
    ProtoString_14132B2C0* p60;             // 0x60
    Repeated_141345180 tRepeated68;         // 0x68
    long long n80;                          // 0x80
    ProtoString_14132B2C0* p88;             // 0x88
    int n90;                                // 0x90
    bool b94;                               // 0x94
    ProtoString_14132B2C0* p98;             // 0x98
    int nA0;                                // 0xA0

    Message_141345180()
        : pVtbl(g_000000014171A088)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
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
// 0x0000000141345180
Message_141345180* sub_0000000141345180(Message_141345180* pThis)
{
    pThis->pVtbl = g_000000014171A088;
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
