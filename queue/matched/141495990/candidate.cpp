extern const char g_0000000141734848[];   // 0x0000000141734848
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct LiteString_141495990
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141495990()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

struct RepeatedPtrField_141495990
{
    void** ppElements;                      // +0x00
    int nSize;                              // +0x08
    int nAllocated;                         // +0x0C
    int nCapacity;                          // +0x10

    RepeatedPtrField_141495990() : ppElements(0), nSize(0), nAllocated(0), nCapacity(0) {}
};

// A generated protobuf (2.x) lite message, 0x118 bytes.
struct Message_141495990
{
    const void* pVtbl;                         // 0x00
    LiteString_141495990 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    ProtoString_14132B2C0* p38;
    ProtoString_14132B2C0* p40;
    ProtoString_14132B2C0* p48;
    ProtoString_14132B2C0* p50;
    unsigned long long n58;
    ProtoString_14132B2C0* p60;
    RepeatedPtrField_141495990 t68;
    RepeatedPtrField_141495990 t80;
    ProtoString_14132B2C0* p98;
    unsigned long long nA0;
    RepeatedPtrField_141495990 tA8;
    RepeatedPtrField_141495990 tC0;
    RepeatedPtrField_141495990 tD8;
    ProtoString_14132B2C0* pF0;
    ProtoString_14132B2C0* pF8;
    RepeatedPtrField_141495990 t100;

    Message_141495990();
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p38 = pEmpty;
        p40 = pEmpty;
        p48 = pEmpty;
        p50 = pEmpty;
        n58 = 0;
        p60 = pEmpty;
        p98 = pEmpty;
        nA0 = 0;
        pF0 = pEmpty;
        pF8 = pEmpty;
    }
};

// 0x0000000141495990
Message_141495990::Message_141495990()
    : pVtbl(g_0000000141734848)
{
    SharedCtor();
}
