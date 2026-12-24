// Constructor: installs the vtable, starts the name as an empty inline string, clears the two blocks of counters, calls
// 0x140713320 and finally clears the pointer at 0x30.

struct InlineString16_00000001413C1E10
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16_00000001413C1E10()
        : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

extern char g_000000014178E200[];   // 0x000000014178E200
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Object_00000001413C1E10
{
    void* pVtbl;                            // 0x00
    InlineString16_00000001413C1E10 tName;  // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    int n48;                                // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    int n60;                                // 0x60

    Object_00000001413C1E10();
};

// 0x00000001413C1E10
Object_00000001413C1E10::Object_00000001413C1E10()
    : pVtbl(g_000000014178E200), p38(0), p40(0), n48(0), p50(0), p58(0), n60(0)
{
    ::google::protobuf::internal::GetEmptyString();
    p30 = 0;
}
