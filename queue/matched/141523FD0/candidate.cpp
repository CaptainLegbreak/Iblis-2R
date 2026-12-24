extern const char g_00000001418214E8[];   // 0x00000001418214E8
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct LiteString_141523FD0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141523FD0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

struct RepeatedPtrField_141523FD0
{
    void** ppElements;                      // +0x00
    int nSize;                              // +0x08
    int nAllocated;                         // +0x0C
    int nCapacity;                          // +0x10

    RepeatedPtrField_141523FD0() : ppElements(0), nSize(0), nAllocated(0), nCapacity(0) {}
};

// A generated protobuf (2.x) lite message, 0x118 bytes.
struct Message_141523FD0
{
    const void* pVtbl;                         // 0x00
    LiteString_141523FD0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* p40;
    ProtoString_1413B9650* p48;
    ProtoString_1413B9650* p50;
    unsigned long long n58;
    ProtoString_1413B9650* p60;
    RepeatedPtrField_141523FD0 t68;
    RepeatedPtrField_141523FD0 t80;
    ProtoString_1413B9650* p98;
    unsigned long long nA0;
    RepeatedPtrField_141523FD0 tA8;
    RepeatedPtrField_141523FD0 tC0;
    RepeatedPtrField_141523FD0 tD8;
    ProtoString_1413B9650* pF0;
    ProtoString_1413B9650* pF8;
    RepeatedPtrField_141523FD0 t100;

    Message_141523FD0();
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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

// 0x0000000141523FD0
Message_141523FD0::Message_141523FD0()
    : pVtbl(g_00000001418214E8)
{
    SharedCtor();
}
