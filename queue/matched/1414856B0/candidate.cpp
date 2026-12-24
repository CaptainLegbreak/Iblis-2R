extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
// Generated protobuf message constructor: installs the vtable, starts the name as an empty inline string, calls 0x1406A3620, then sets the
// default at 0x40 from g_0000000141CFBD30 and clears the counters.

struct InlineString16_00000001414856B0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16_00000001414856B0()
        : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

extern char g_0000000141733B08[];   // 0x0000000141733B08
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Object_00000001414856B0
{
    void* pVtbl;                            // 0x00
    InlineString16_00000001414856B0 tName;  // 0x08
    unsigned int aHasBits[1];               // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    ProtoString_14132B2C0* pName40;         // 0x40
    int n48;                                // 0x48

    Object_00000001414856B0();
};

// 0x00000001414856B0
Object_00000001414856B0::Object_00000001414856B0()
    : pVtbl(g_0000000141733B08)
{
    ::google::protobuf::internal::GetEmptyString();
    pName40 = g_0000000141CFBD30;
    n34 = 0;
    n38 = 0;
    n3C = 0;
    n48 = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
}
