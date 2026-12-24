#include <cstring>

struct ProtoString_14132B2C0;
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object_1411458C0
{
    virtual void* sub_0000000141145930(unsigned int nFlags);   // 0x0000000141145930
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    void* p38;                                // 0x38
    int n40;                                // 0x40
    bool b44;                                // 0x44
    bool b45;                                // 0x45
    char unk0x46[2];
    void* p48;                                // 0x48
    void* p50;                                // 0x50
    void* p58;                                // 0x58
    void* p60;                                // 0x60
    void* p68;                                // 0x68

    Object_1411458C0();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x00000001411458C0
Object_1411458C0::Object_1411458C0()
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
    p48 = g_0000000141CFBD30;
    p50 = g_0000000141CFBD30;
    p58 = g_0000000141CFBD30;
    p60 = g_0000000141CFBD30;
    p68 = g_0000000141CFBD30;
    n40 = 0;
    b44 = 0;
    b45 = 0;
}
