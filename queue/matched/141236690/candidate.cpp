// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000141236740
{
    virtual ~Deletable_0000000141236740();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000141236740* g_0000000141E10028;   // 0x0000000141E10028
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141236740* ChannelRole_default_instance_;   // 0x0000000141E10018
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141236740* g_0000000141E10020;   // 0x0000000141E10020
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* ChannelPrivilegeSet_descriptor_;   // 0x0000000141F67340
extern void* ChannelRole_descriptor_;   // 0x0000000141F67330
extern void* ChannelRoleSet_descriptor_;   // 0x0000000141F67358

void sub_0000000141236600(void* p1, void* p2);   // 0x0000000141236600
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();   // 0x00000001412367E0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141236690
void* sub_0000000141236690(void* p1, void* p2)
{
    sub_0000000141236600(p1, p2);
    Deletable_0000000141236740* pFirst = g_0000000141E10028;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
        pFirst = g_0000000141E10028;
    }
    void* pFirstName = ChannelPrivilegeSet_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000141236740* pSecond = ChannelRole_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
        pSecond = ChannelRole_default_instance_;
    }
    void* pSecondName = ChannelRole_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000141236740* pThird = g_0000000141E10020;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_role_set_2eproto();
        pThird = g_0000000141E10020;
    }
    void* pThirdName = ChannelRoleSet_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}
