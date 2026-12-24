#include <cstring>

struct ProtoString_14132B2C0;
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object_1411F08F0
{
    virtual void* sub_00000001411F0960(unsigned int nFlags);   // 0x00000001411F0960
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    bool b3C;                                // 0x3C
    char unk0x3d[3];
    void* p40;                                // 0x40
    void* p48;                                // 0x48
    void* p50;                                // 0x50
    int n58;                                // 0x58
    char unk0x5c[4];

    Object_1411F08F0();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x00000001411F08F0
Object_1411F08F0::Object_1411F08F0()
{
    p08 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p50 = g_0000000141CFBD30;
    p18 = 0;
    p20 = 0;
    n38 = 0;
    p28 = 0;
    p30 = 0;
    p40 = 0;
    b3C = 0;
    p48 = 0;
    n58 = 0;
}
