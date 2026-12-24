#include <cstring>

struct ProtoString_1413B9650;
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Object_1411A68D0
{
    virtual void* sub_00000001411A6930(unsigned int nFlags);   // 0x00000001411A6930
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

    Object_1411A68D0();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x00000001411A68D0
Object_1411A68D0::Object_1411A68D0()
{
    p08 = 0;
    p30 = 0;
    n38 = 0;
    n3C = 0;
    n40 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p28 = g_0000000141DEAF58;
    p18 = 0;
    p20 = 0;
    n48 = 1;
    n4C = 0;
    aOneofCase[0] = 0;
}
