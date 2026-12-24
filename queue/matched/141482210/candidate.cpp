// 0x0000000141482210  lane 2r-djd1
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_0000000141733678[];   // 0x0000000141733678
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct String_141482210
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141482210()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141482210
{
    const void* pVtbl;

    Base_141482210() { pVtbl = g_0000000141733678; }
};

struct Object_141482210 : Base_141482210
{
    String_141482210 tName;                 // 0x08
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pText38;         // 0x38
    long long nUnk40;                       // 0x40
    ProtoString_14132B2C0* pText48;         // 0x48
    ProtoString_14132B2C0* pText50;         // 0x50

    Object_141482210();
};

// 0x0000000141482210
Object_141482210::Object_141482210()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    nCachedSize = 0;
    pText38 = pEmpty;
    pText48 = pEmpty;
    pText50 = pEmpty;
    nUnk40 = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
