#include <cstring>

struct ProtoString_14132B2C0;
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Object_141122210
{
    virtual void* sub_0000000141122270(unsigned int nFlags);   // 0x0000000141122270
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28
    void* p30;                                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char unk0x44[4];
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    char unk0x50[8];
    unsigned int aOneofCase[1];                      // 0x58
    char unk0x5c[4];

    Object_141122210();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x0000000141122210
Object_141122210::Object_141122210()
{
    p08 = 0;
    p30 = 0;
    n38 = 0;
    n3C = 0;
    n40 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p28 = g_0000000141CFBD30;
    p18 = 0;
    p20 = 0;
    n48 = 1;
    n4C = 0;
    aOneofCase[0] = 0;
}
