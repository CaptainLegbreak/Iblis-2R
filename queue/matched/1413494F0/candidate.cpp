extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_000000014171A5C8[];   // 0x000000014171A5C8
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// The unknown-fields string, with its 16-byte inline buffer.
struct String_1413494F0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char szBuffer[16];                  // 0x18

    String_1413494F0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

// A repeated field with element storage and a count.
struct RepeatedA_1413494F0
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08
    int nThird;                         // 0x10

    RepeatedA_1413494F0() : pFirst(0), pSecond(0), nThird(0) {}
};

// A repeated field with element storage.
struct RepeatedB_1413494F0
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08

    RepeatedB_1413494F0() : pFirst(0), pSecond(0) {}
};

// A lite protobuf message with two strings, two repeated fields and several scalars.
struct Msg_1413494F0
{
    const void* pVtbl;                  // 0x00
    String_1413494F0 tUnknown;          // 0x08
    unsigned aHasBits[1];               // 0x30
    int nCachedSize;                    // 0x34
    void* p38;                          // 0x38
    ProtoString_14132B2C0* pFirst;      // 0x40
    void* p48;                          // 0x48
    ProtoString_14132B2C0* pSecond;     // 0x50
    void* p58;                          // 0x58
    RepeatedA_1413494F0 tRepeatedA;     // 0x60
    int n78;                            // 0x78
    bool b7C;                           // 0x7C
    RepeatedB_1413494F0 tRepeatedB;     // 0x80
    int n90;                            // 0x90

    Msg_1413494F0();
};

// 0x00000001413494F0
Msg_1413494F0::Msg_1413494F0() : pVtbl(g_000000014171A5C8)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    nCachedSize = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
    pFirst = pEmpty;
    pSecond = pEmpty;
    p38 = 0;
    p48 = 0;
    p58 = 0;
    n78 = 0;
    b7C = false;
    n90 = 0;
}
