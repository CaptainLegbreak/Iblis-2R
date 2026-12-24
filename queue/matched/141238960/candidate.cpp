// 0x0000000141238960  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406A4420
{
    virtual ~Deletable_00000001406A4420();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406A4420* g_0000000141D21328;   // 0x0000000141D21328
extern Deletable_00000001406A4420* g_0000000141D21320;   // 0x0000000141D21320
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSServiceOptions_descriptor_;   // 0x0000000141E78C28
extern const ::google::protobuf::Descriptor* SDKServiceOptions_descriptor_;   // 0x0000000141E78C38

void sub_00000001412388D0(void* p1, void* p2);   // 0x00000001412388D0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();   // 0x0000000141238AC0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141238960
void* sub_0000000141238960(void* p1, void* p2)
{
    sub_00000001412388D0(p1, p2);
    Deletable_00000001406A4420* pFirst = g_0000000141D21328;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();
        pFirst = g_0000000141D21328;
    }
    void* pFirstName = (void*)BGSServiceOptions_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406A4420* pSecond = g_0000000141D21320;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();
        pSecond = g_0000000141D21320;
    }
    void* pSecondName = (void*)SDKServiceOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
