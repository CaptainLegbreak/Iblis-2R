// 0x00000001415167D0  lane 2r-djd1
// Shared part of a message constructor: runs the descriptor init, points the two string fields at the shared empty
// string and zeroes the other fields.
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct sub_00000001415167D0_Msg
{
    char pad00[0x30];
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    void* p58;
    ProtoString_1413B9650* pA;                  // 0x60
    void* p68;
    void* p70;
    ProtoString_1413B9650* pB;                  // 0x78
    void* p80;
    void* p88;
    void* p90;
    void* p98;
    int nA0;                                    // 0xA0
};

// 0x00000001415167D0
void sub_00000001415167D0(sub_00000001415167D0_Msg* m)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
