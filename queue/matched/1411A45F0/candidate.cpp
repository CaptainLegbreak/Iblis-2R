#include <cstring>

struct ProtoString_1413B9650;
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Object_1411A45F0
{
    virtual void* sub_00000001411A4650(unsigned int nFlags);   // 0x00000001411A4650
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
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    char unk0x4c[4];
    int n50;                                // 0x50
    char unk0x54[4];

    Object_1411A45F0();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x00000001411A45F0
Object_1411A45F0::Object_1411A45F0()
{
    p08 = 0;
    p20 = 0;
    n28 = 0;
    n2C = 0;
    n30 = 0;
    p38 = 0;
    n40 = 0;
    n44 = 0;
    n48 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p18 = g_0000000141DEAF58;
    n50 = 0;
}
