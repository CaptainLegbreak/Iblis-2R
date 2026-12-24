#include <cstring>

struct ProtoString_14132B2C0;
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Message_00000001411E3B10
{
    virtual void* sub_00000001411E2800(unsigned int nFlags);   // 0x00000001411E2800
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    char unk0x5c[4];

    Message_00000001411E3B10(const Message_00000001411E3B10& from);
    void MergeFrom(const Message_00000001411E3B10& from);   // 0x00000001411E3B10
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x00000001411E2860
Message_00000001411E3B10::Message_00000001411E3B10(const Message_00000001411E3B10& from)
{
    p08 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p18 = g_0000000141CFBD30;
    p20 = g_0000000141CFBD30;
    n28 = 1;
    n2C = 0;
    n30 = 0;
    n34 = 1065353216;
    n38 = 0;
    n3C = 0;
    n40 = 0;
    n44 = 0;
    n48 = 0;
    n4C = 0;
    n50 = 0;
    n54 = 0;
    n58 = 0;
    MergeFrom(from);
}
