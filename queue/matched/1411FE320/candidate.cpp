// 0x00000001411FE320  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001411FE3A0
{
    virtual ~Deletable_00000001411FE3A0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001411FE3A0* g_0000000141D21110;   // 0x0000000141D21110
extern Deletable_00000001411FE3A0* g_0000000141D21118;   // 0x0000000141D21118
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* WordFilter_descriptor_;   // 0x0000000141E787B8
extern const ::google::protobuf::Descriptor* WordFilters_descriptor_;   // 0x0000000141E78798

void sub_00000001411FE290(void* p1, void* p2);   // 0x00000001411FE290
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fprofanity_filter_config_2eproto();   // 0x00000001411FE410
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411FE320
void* sub_00000001411FE320(void* p1, void* p2)
{
    sub_00000001411FE290(p1, p2);
    Deletable_00000001411FE3A0* pFirst = g_0000000141D21110;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fprofanity_filter_config_2eproto();
        pFirst = g_0000000141D21110;
    }
    void* pFirstName = (void*)WordFilter_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001411FE3A0* pSecond = g_0000000141D21118;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fprofanity_filter_config_2eproto();
        pSecond = g_0000000141D21118;
    }
    void* pSecondName = (void*)WordFilters_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
