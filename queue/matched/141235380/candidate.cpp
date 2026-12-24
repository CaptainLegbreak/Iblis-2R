#include <cstring>

struct ProtoString_14132B2C0;
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object_141235380
{
    virtual void* sub_00000001412353F0(unsigned int nFlags);   // 0x00000001412353F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    char unk0x3c[4];
    void* p40;                                // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    char unk0x54[4];
    void* p58;                                // 0x58
    int n60;                                // 0x60
    char unk0x64[4];

    Object_141235380();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x0000000141235380
Object_141235380::Object_141235380()
{
    p08 = 0;
    p28 = 0;
    n30 = 0;
    n34 = 0;
    n38 = 0;
    p40 = 0;
    n48 = 0;
    n4C = 0;
    n50 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p20 = g_0000000141CFBD30;
    p58 = g_0000000141CFBD30;
    p18 = 0;
    n60 = 1;
}
