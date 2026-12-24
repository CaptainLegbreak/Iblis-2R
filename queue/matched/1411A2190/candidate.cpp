// 0x00000001411A2190  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001411A2210
{
    virtual ~Deletable_00000001411A2210();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001411A2210* g_0000000141D20D80;   // 0x0000000141D20D80
extern Deletable_00000001411A2210* TitleIconContentHandle_default_instance_;   // 0x0000000141D20D88
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ContentHandle_descriptor_;   // 0x0000000141E77FE0
extern const ::google::protobuf::Descriptor* TitleIconContentHandle_descriptor_;   // 0x0000000141E77FD0

void sub_00000001411A2100(void* p1, void* p2);   // 0x00000001411A2100
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();   // 0x00000001411A2280
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411A2190
void* sub_00000001411A2190(void* p1, void* p2)
{
    sub_00000001411A2100(p1, p2);
    Deletable_00000001411A2210* pFirst = g_0000000141D20D80;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();
        pFirst = g_0000000141D20D80;
    }
    void* pFirstName = (void*)ContentHandle_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001411A2210* pSecond = TitleIconContentHandle_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();
        pSecond = TitleIconContentHandle_default_instance_;
    }
    void* pSecondName = (void*)TitleIconContentHandle_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
