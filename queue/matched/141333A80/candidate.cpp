// Constructor: installs the vtable, starts the name as an empty inline string, clears the two blocks of counters, calls
// 0x1406A3620 and finally clears the pointer at 0x30.

struct InlineString16_0000000141333A80
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16_0000000141333A80()
        : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

extern char g_00000001416A0D28[];   // 0x00000001416A0D28
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Object_0000000141333A80
{
    void* pVtbl;                            // 0x00
    InlineString16_0000000141333A80 tName;  // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    int n48;                                // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    int n60;                                // 0x60

    Object_0000000141333A80();
};

// 0x0000000141333A80
Object_0000000141333A80::Object_0000000141333A80()
    : pVtbl(g_00000001416A0D28), p38(0), p40(0), n48(0), p50(0), p58(0), n60(0)
{
    ::google::protobuf::internal::GetEmptyString();
    p30 = 0;
}
