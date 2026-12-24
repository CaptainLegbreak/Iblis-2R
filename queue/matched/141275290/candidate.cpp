#include <cstring>

struct ProtoString_1413B9650;
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Object_141275290
{
    virtual void* sub_0000000141275300(unsigned int nFlags);   // 0x0000000141275300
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

    Object_141275290();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x0000000141275290
Object_141275290::Object_141275290()
{
    p08 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p50 = g_0000000141DEAF58;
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
