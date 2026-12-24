// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_1412038F0
{
    virtual ~Deletable_1412038F0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_1412038F0* g_0000000141D21150;   // 0x0000000141D21150
extern Deletable_1412038F0* g_0000000141D21140;   // 0x0000000141D21140
extern Deletable_1412038F0* g_0000000141D21148;   // 0x0000000141D21148
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LogonOptions_descriptor_;   // 0x0000000141E78838
extern const ::google::protobuf::Descriptor* LogonRecord_descriptor_;   // 0x0000000141E78810
extern const ::google::protobuf::Descriptor* LogonQueueState_descriptor_;   // 0x0000000141E78840

void sub_00000001412037B0(void* p1, void* p2);   // 0x00000001412037B0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_types_2eproto();   // 0x00000001412039C0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141203840
void* sub_0000000141203840(void* p1, void* p2)
{
    sub_00000001412037B0(p1, p2);
    Deletable_1412038F0* pFirst = g_0000000141D21150;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_types_2eproto();
        pFirst = g_0000000141D21150;
    }
    void* pFirstName = (void*)LogonOptions_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_1412038F0* pSecond = g_0000000141D21140;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_types_2eproto();
        pSecond = g_0000000141D21140;
    }
    void* pSecondName = (void*)LogonRecord_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_1412038F0* pThird = g_0000000141D21148;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_types_2eproto();
        pThird = g_0000000141D21148;
    }
    void* pThirdName = (void*)LogonQueueState_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}
