// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_0000000141201820
{
    virtual ~Deletable_0000000141201820();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000141201820* LogonRequest_default_instance_;   // 0x0000000141D21120
extern Deletable_0000000141201820* g_0000000141D21138;   // 0x0000000141D21138
extern Deletable_0000000141201820* g_0000000141D21130;   // 0x0000000141D21130
extern Deletable_0000000141201820* g_0000000141D21128;   // 0x0000000141D21128
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LogonRequest_descriptor_;   // 0x0000000141E787F0
extern const ::google::protobuf::Descriptor* VerifyAuthTokenRequest_descriptor_;   // 0x0000000141E787C8
extern const ::google::protobuf::Descriptor* GenerateAuthTokenRequest_descriptor_;   // 0x0000000141E787E0
extern const ::google::protobuf::Descriptor* GenerateAuthTokenResponse_descriptor_;   // 0x0000000141E787F8

void sub_00000001412016A0(void* p1, void* p2);   // 0x00000001412016A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();   // 0x00000001412018E0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141201730
void* sub_0000000141201730(void* p1, void* p2)
{
    sub_00000001412016A0(p1, p2);
    Deletable_0000000141201820* pFirst = LogonRequest_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();
        pFirst = LogonRequest_default_instance_;
    }
    void* pFirstName = (void*)LogonRequest_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000141201820* pSecond = g_0000000141D21138;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();
        pSecond = g_0000000141D21138;
    }
    void* pSecondName = (void*)VerifyAuthTokenRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_0000000141201820* pThird = g_0000000141D21130;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();
        pThird = g_0000000141D21130;
    }
    void* pThirdName = (void*)GenerateAuthTokenRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
    Deletable_0000000141201820* pFourth = g_0000000141D21128;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();
        pFourth = g_0000000141D21128;
    }
    void* pFourthName = (void*)GenerateAuthTokenResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pFourthName, reinterpret_cast<Owned_1406A91E0*>(pFourth));
}
