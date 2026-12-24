#include <cstring>

struct ProtoString_1413B9650;
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Object_1411CA020
{
    virtual void* sub_00000001411CA090(unsigned int nFlags);   // 0x00000001411CA090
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

    Object_1411CA020();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x00000001411CA020
Object_1411CA020::Object_1411CA020()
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
    p48 = g_0000000141DEAF58;
    p50 = g_0000000141DEAF58;
    p58 = g_0000000141DEAF58;
    p60 = g_0000000141DEAF58;
    p68 = g_0000000141DEAF58;
    n40 = 0;
    b44 = 0;
    b45 = 0;
}
