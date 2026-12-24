#include <cstring>

struct ProtoString_1413B9650;
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_ProtoMerge
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    ProtoString_ProtoMerge()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

struct Object_141521F90
{
    virtual void* sub_0000000141522020(unsigned int nFlags);   // 0x0000000141522020
    ProtoString_ProtoMerge tUnknownFields;  // 0x08
    unsigned int nHasBits;                           // 0x30
    int nCachedSize;                        // 0x34
    void* p38;                                // 0x38
    void* p40;                                // 0x40
    void* p48;                                // 0x48
    void* p50;                                // 0x50
    void* p58;                                // 0x58
    void* p60;                                // 0x60
    void* p68;                                // 0x68
    void* p70;                                // 0x70
    void* p78;                                // 0x78
    int n80;                                // 0x80
    int n84;                                // 0x84
    int n88;                                // 0x88
    char unk0x8c[4];
    void* p90;                                // 0x90

    Object_141521F90();
};

// A message's constructor: its members cleared, its strings at the shared empty string.
// 0x0000000141521F90
Object_141521F90::Object_141521F90()
{
    p78 = 0;
    n80 = 0;
    n84 = 0;
    n88 = 0;
    ::google::protobuf::internal::GetEmptyString();
    nCachedSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    p38 = g_0000000141DEAF58;
    p40 = g_0000000141DEAF58;
    p50 = g_0000000141DEAF58;
    p58 = g_0000000141DEAF58;
    p68 = g_0000000141DEAF58;
    p70 = g_0000000141DEAF58;
    p90 = g_0000000141DEAF58;
    p48 = 0;
    p60 = 0;
}
