#include <cstring>

struct ProtoString_14132B2C0;
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object_1411F8890
{
    virtual void* sub_00000001411F88F0(unsigned int nFlags);   // 0x00000001411F88F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    int n48;                                // 0x48
    char unk0x4c[4];

    Object_1411F8890();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x00000001411F8890
Object_1411F8890::Object_1411F8890()
{
    p08 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p18 = g_0000000141CFBD30;
    p20 = g_0000000141CFBD30;
    p28 = g_0000000141CFBD30;
    p30 = g_0000000141CFBD30;
    p38 = g_0000000141CFBD30;
    p40 = g_0000000141CFBD30;
    n48 = 0;
}
