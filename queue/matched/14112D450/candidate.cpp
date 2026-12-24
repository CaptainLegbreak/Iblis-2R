#include <cstring>

struct ProtoString_14132B2C0;
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
struct Message_000000014112DBF0
{
    virtual void* sub_000000014112D3F0(unsigned int nFlags);   // 0x000000014112D3F0
    void* p08;                                // 0x08
    unsigned int nHasBits;                           // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                                // 0x18
    void* p20;                                // 0x20
    void* p28;                                // 0x28

    Message_000000014112DBF0(const Message_000000014112DBF0& from);
    void MergeFrom(const Message_000000014112DBF0& from);   // 0x000000014112DBF0
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x000000014112D450
Message_000000014112DBF0::Message_000000014112DBF0(const Message_000000014112DBF0& from)
{
    p08 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p18 = g_0000000141CFBD30;
    p20 = 0;
    p28 = 0;
    MergeFrom(from);
}
