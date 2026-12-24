#include <cstring>

struct ProtoString_1413B9650;
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Message_00000001411B2EE0
{
    virtual void* sub_00000001411B2B40(unsigned int nFlags);   // 0x00000001411B2B40
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    int n28; int n2C;                                // 0x28

    Message_00000001411B2EE0(const Message_00000001411B2EE0& from);
    void MergeFrom(const Message_00000001411B2EE0& from);   // 0x00000001411B2EE0
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x00000001411B2BA0
Message_00000001411B2EE0::Message_00000001411B2EE0(const Message_00000001411B2EE0& from)
{
    p08 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p18 = g_0000000141DEAF58;
    p20 = g_0000000141DEAF58;
    n28 = 0;
    n2C = 0;
    MergeFrom(from);
}
