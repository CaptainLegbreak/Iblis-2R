#include <cstring>

struct ProtoString_14132B2C0;
// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
#ifndef EXTENSIONS_DEFINED
#define EXTENSIONS_DEFINED
// google::protobuf::internal::ExtensionSet: an empty tree whose links point at itself.
struct ExtensionSet_ProtoMerge
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    bool bRed;                              // 0x18
    char unk0x19[7];
    void* nSize;                            // 0x20

    __forceinline ExtensionSet_ProtoMerge()
    {
        pRoot = nullptr;
        pFirst = this;
        pLast = this;
        bRed = false;
        nSize = nullptr;
    }
};
#endif
struct Object_141220D00
{
    virtual void* sub_0000000141220D60(unsigned int nFlags);   // 0x0000000141220D60
    ExtensionSet_ProtoMerge tExtensions;                // 0x08
    void* p30;                                // 0x30
    unsigned int nHasBits;                           // 0x38
    int nCachedSize;                        // 0x3C
    void* p40;                                // 0x40
    void* p48;                                // 0x48

    Object_141220D00();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x0000000141220D00
Object_141220D00::Object_141220D00()
{
    p30 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p40 = g_0000000141CFBD30;
    p48 = 0;
}
