// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_000000014123E320
{
    virtual ~Deletable_000000014123E320();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_000000014123E320* g_0000000141D21360;   // 0x0000000141D21360
extern Deletable_000000014123E320* g_0000000141D21358;   // 0x0000000141D21358
extern Deletable_000000014123E320* g_0000000141D21368;   // 0x0000000141D21368
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* UnsignedIntRange_descriptor_;   // 0x0000000141E78CA8
extern const ::google::protobuf::Descriptor* SignedIntRange_descriptor_;   // 0x0000000141E78CC0
extern const ::google::protobuf::Descriptor* FloatRange_descriptor_;   // 0x0000000141E78CB0

void sub_000000014123E1E0(void* p1, void* p2);   // 0x000000014123E1E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();   // 0x000000014123E3C0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014123E270
void* sub_000000014123E270(void* p1, void* p2)
{
    sub_000000014123E1E0(p1, p2);
    Deletable_000000014123E320* pFirst = g_0000000141D21360;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        pFirst = g_0000000141D21360;
    }
    void* pFirstName = (void*)UnsignedIntRange_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_000000014123E320* pSecond = g_0000000141D21358;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        pSecond = g_0000000141D21358;
    }
    void* pSecondName = (void*)SignedIntRange_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_000000014123E320* pThird = g_0000000141D21368;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        pThird = g_0000000141D21368;
    }
    void* pThirdName = (void*)FloatRange_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}
