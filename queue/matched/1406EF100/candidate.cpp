#include <cstring>

struct ProtoString_14132B2C0;
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object_1406EF100
{
    virtual void* sub_00000001406EF160(unsigned int nFlags);   // 0x00000001406EF160
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char unk0x34[4];
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    void* p48;                                // 0x48
    void* p50;                                // 0x50
    int n58;                                // 0x58
    char unk0x5c[4];

    Object_1406EF100();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x00000001406EF100
Object_1406EF100::Object_1406EF100()
{
    p08 = 0;
    p20 = 0;
    n28 = 0;
    n2C = 0;
    n30 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p18 = g_0000000141CFBD30;
    p38 = 0;
    p40 = 0;
    p48 = 0;
    n58 = 0;
    p50 = 0;
}
