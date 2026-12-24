#include <cstring>

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417A5CD0[];   // 0x00000001417A5CD0
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct sub_0000000140D75F50_Msg
{
    const void* pVtbl;                       // 0x00
    void* pMetadata;                         // 0x08
    unsigned aHasBits[1];                    // 0x10
    int nCachedSize;                         // 0x14
    ProtoString_1413B9650* pA;               // 0x18
    ProtoString_1413B9650* pB;               // 0x20
    void* p28;                               // 0x28
    void* p30;                               // 0x30
    void* p38;                               // 0x38
    void* p40;                               // 0x40
    void* pRepeatedArena;                    // 0x48
    void* pRepeatedSizes;                    // 0x50
    int nRepeated58;                         // 0x58
    void* p60;                               // 0x60
    void* p68;                               // 0x68
    void* p70;                               // 0x70
    void* p78;                               // 0x78
    void* p80;                               // 0x80
    void* p88;                               // 0x88
    void* p90;                               // 0x90
    void* p98;                               // 0x98
    void* pA0;                               // 0xA0
};

// 0x0000000140D75F50
sub_0000000140D75F50_Msg* sub_0000000140D75F50(sub_0000000140D75F50_Msg* m)
{
    m->pVtbl = g_00000001417A5CD0;
    m->pMetadata = 0;
    m->pRepeatedArena = 0;
    m->pRepeatedSizes = 0;
    m->nRepeated58 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->nCachedSize = 0;
    m->pA = pEmpty;
    m->pB = pEmpty;
    m->p28 = 0;
    m->p30 = 0;
    m->p38 = 0;
    m->p40 = 0;
    m->p60 = 0;
    m->p68 = 0;
    m->p70 = 0;
    m->p78 = 0;
    m->p80 = 0;
    m->p88 = 0;
    m->p90 = 0;
    m->p98 = 0;
    m->pA0 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}
