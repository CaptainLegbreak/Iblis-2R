// 0x00000001411E2380  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001411E2400
{
    virtual ~Deletable_00000001411E2400();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001411E2400* g_0000000141D20FF8;   // 0x0000000141D20FF8
extern Deletable_00000001411E2400* g_0000000141D21000;   // 0x0000000141D21000
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* RPCMethodConfig_descriptor_;   // 0x0000000141E78530
extern const ::google::protobuf::Descriptor* RPCMeterConfig_descriptor_;   // 0x0000000141E78548

void sub_00000001411E22F0(void* p1, void* p2);   // 0x00000001411E22F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_config_2eproto();   // 0x00000001411E2470
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411E2380
void* sub_00000001411E2380(void* p1, void* p2)
{
    sub_00000001411E22F0(p1, p2);
    Deletable_00000001411E2400* pFirst = g_0000000141D20FF8;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_config_2eproto();
        pFirst = g_0000000141D20FF8;
    }
    void* pFirstName = (void*)RPCMethodConfig_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001411E2400* pSecond = g_0000000141D21000;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_config_2eproto();
        pSecond = g_0000000141D21000;
    }
    void* pSecondName = (void*)RPCMeterConfig_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
