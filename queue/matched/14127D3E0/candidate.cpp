#include <cstring>

struct ProtoString_1413B9650;
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Object_14127D3E0
{
    virtual void* sub_000000014127D440(unsigned int nFlags);   // 0x000000014127D440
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

    Object_14127D3E0();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x000000014127D3E0
Object_14127D3E0::Object_14127D3E0()
{
    p08 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p18 = g_0000000141DEAF58;
    p20 = g_0000000141DEAF58;
    p28 = g_0000000141DEAF58;
    p30 = g_0000000141DEAF58;
    p38 = g_0000000141DEAF58;
    p40 = g_0000000141DEAF58;
    n48 = 0;
}
