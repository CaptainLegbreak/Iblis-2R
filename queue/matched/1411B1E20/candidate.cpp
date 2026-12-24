// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_00000001411B1ED0
{
    virtual ~Deletable_00000001411B1ED0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001411B1ED0* g_0000000141D20E00;   // 0x0000000141D20E00
extern Deletable_00000001411B1ED0* ChannelRole_default_instance_;   // 0x0000000141D20DF0
extern Deletable_00000001411B1ED0* g_0000000141D20DF8;   // 0x0000000141D20DF8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ChannelPrivilegeSet_descriptor_;   // 0x0000000141E780D0
extern const ::google::protobuf::Descriptor* ChannelRole_descriptor_;   // 0x0000000141E780C0
extern const ::google::protobuf::Descriptor* ChannelRoleSet_descriptor_;   // 0x0000000141E780E8

void sub_00000001411B1D90(void* p1, void* p2);   // 0x00000001411B1D90
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();   // 0x00000001411B1F70
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411B1E20
void* sub_00000001411B1E20(void* p1, void* p2)
{
    sub_00000001411B1D90(p1, p2);
    Deletable_00000001411B1ED0* pFirst = g_0000000141D20E00;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
        pFirst = g_0000000141D20E00;
    }
    void* pFirstName = (void*)ChannelPrivilegeSet_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001411B1ED0* pSecond = ChannelRole_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
        pSecond = ChannelRole_default_instance_;
    }
    void* pSecondName = (void*)ChannelRole_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_00000001411B1ED0* pThird = g_0000000141D20DF8;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
        pThird = g_0000000141D20DF8;
    }
    void* pThirdName = (void*)ChannelRoleSet_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}
