extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
// Generated protobuf message constructor: installs the vtable, starts the name as an empty inline string, calls 0x140713320, then sets the
// default at 0x40 from g_0000000141DEAF58 and clears the counters.

struct InlineString16_0000000141513CF0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16_0000000141513CF0()
        : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

extern char g_0000000141820748[];   // 0x0000000141820748
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Object_0000000141513CF0
{
    void* pVtbl;                            // 0x00
    InlineString16_0000000141513CF0 tName;  // 0x08
    unsigned int aHasBits[1];               // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    ProtoString_1413B9650* pName40;         // 0x40
    int n48;                                // 0x48

    Object_0000000141513CF0();
};

// 0x0000000141513CF0
Object_0000000141513CF0::Object_0000000141513CF0()
    : pVtbl(g_0000000141820748)
{
    ::google::protobuf::internal::GetEmptyString();
    pName40 = g_0000000141DEAF58;
    n34 = 0;
    n38 = 0;
    n3C = 0;
    n48 = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
