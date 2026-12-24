// 0x0000000141510850  lane 2r-djd1
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141820318[];   // 0x0000000141820318
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_141510850
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141510850()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141510850
{
    const void* pVtbl;

    Base_141510850() { pVtbl = g_0000000141820318; }
};

struct Object_141510850 : Base_141510850
{
    String_141510850 tName;                 // 0x08
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pText38;         // 0x38
    long long nUnk40;                       // 0x40
    ProtoString_1413B9650* pText48;         // 0x48
    ProtoString_1413B9650* pText50;         // 0x50

    Object_141510850();
};

// 0x0000000141510850
Object_141510850::Object_141510850()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    nCachedSize = 0;
    pText38 = pEmpty;
    pText48 = pEmpty;
    pText50 = pEmpty;
    nUnk40 = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
