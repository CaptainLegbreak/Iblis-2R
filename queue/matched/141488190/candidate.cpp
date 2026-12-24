// 0x0000000141488190  lane 2r-djd1
// Shared part of a message constructor: runs the descriptor init, points the two string fields at the shared empty
// string and zeroes the other fields.
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct sub_0000000141488190_Msg
{
    char pad00[0x30];
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    void* p58;
    ProtoString_14132B2C0* pA;                  // 0x60
    void* p68;
    void* p70;
    ProtoString_14132B2C0* pB;                  // 0x78
    void* p80;
    void* p88;
    void* p90;
    void* p98;
    int nA0;                                    // 0xA0
};

// 0x0000000141488190
void sub_0000000141488190(sub_0000000141488190_Msg* m)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    m->p30 = 0;
    m->p38 = 0;
    m->p40 = 0;
    m->p48 = 0;
    m->p50 = 0;
    m->p58 = 0;
    m->pA = pEmpty;
    m->nA0 = 0;
    m->p68 = 0;
    m->p70 = 0;
    m->pB = pEmpty;
    m->p80 = 0;
    m->p88 = 0;
    m->p90 = 0;
    m->p98 = 0;
}
