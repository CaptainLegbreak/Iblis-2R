// Registers twelve generated messages' default instances by name, building them on first use.

struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern void* GetRanksRequest_default_instance_;   // 0x0000000141E0FA90
extern void* g_0000000141E0FA48;   // 0x0000000141E0FA48
extern void* GetRanksByPositionRequest_default_instance_;   // 0x0000000141E0FAA0
extern void* g_0000000141E0FA60;   // 0x0000000141E0FA60
extern void* g_0000000141E0FA98;   // 0x0000000141E0FA98
extern void* g_0000000141E0FA78;   // 0x0000000141E0FA78
extern void* g_0000000141E0FA88;   // 0x0000000141E0FA88
extern void* g_0000000141E0FA68;   // 0x0000000141E0FA68
extern void* g_0000000141E0FA80;   // 0x0000000141E0FA80
extern void* g_0000000141E0FA70;   // 0x0000000141E0FA70
extern void* GetRanksByClubIdRequest_default_instance_;   // 0x0000000141E0FA50
extern void* g_0000000141E0FA58;   // 0x0000000141E0FA58
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GetRanksRequest_descriptor_;   // 0x0000000141F66780
extern const ::google::protobuf::Descriptor* GetRanksResponse_descriptor_;   // 0x0000000141F66758
extern const ::google::protobuf::Descriptor* GetRanksByPositionRequest_descriptor_;   // 0x0000000141F66708
extern const ::google::protobuf::Descriptor* GetRanksByPositionResponse_descriptor_;   // 0x0000000141F66710
extern const ::google::protobuf::Descriptor* GetRanksByPositionRangeRequest_descriptor_;   // 0x0000000141F66748
extern const ::google::protobuf::Descriptor* GetRanksByPositionRangeResponse_descriptor_;   // 0x0000000141F66790
extern const ::google::protobuf::Descriptor* GetRanksByEntityRangeRequest_descriptor_;   // 0x0000000141F666F0
extern const ::google::protobuf::Descriptor* GetRanksByEntityRangeResponse_descriptor_;   // 0x0000000141F666F8
extern const ::google::protobuf::Descriptor* GetRanksByEntityIdsRequest_descriptor_;   // 0x0000000141F66768
extern const ::google::protobuf::Descriptor* GetRanksByEntityIdsResponse_descriptor_;   // 0x0000000141F66760
extern const ::google::protobuf::Descriptor* GetRanksByClubIdRequest_descriptor_;   // 0x0000000141F66770
extern const ::google::protobuf::Descriptor* GetRanksByClubIdResponse_descriptor_;   // 0x0000000141F66720

void sub_00000001411AF390(void* p1, void* p2);   // 0x00000001411AF390
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();   // 0x00000001411AF8C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411AF420
void* sub_00000001411AF420(void* p1, void* p2)
{
    sub_00000001411AF390(p1, p2);
    void* pRegistry;
    void* pInstance0 = GetRanksRequest_default_instance_;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance0 = GetRanksRequest_default_instance_;
    }
    void* pName0 = (void*)GetRanksRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName0, static_cast<Owned_140718EE0*>(pInstance0));
    void* pInstance1 = g_0000000141E0FA48;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance1 = g_0000000141E0FA48;
    }
    void* pName1 = (void*)GetRanksResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName1, static_cast<Owned_140718EE0*>(pInstance1));
    void* pInstance2 = GetRanksByPositionRequest_default_instance_;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance2 = GetRanksByPositionRequest_default_instance_;
    }
    void* pName2 = (void*)GetRanksByPositionRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName2, static_cast<Owned_140718EE0*>(pInstance2));
    void* pInstance3 = g_0000000141E0FA60;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance3 = g_0000000141E0FA60;
    }
    void* pName3 = (void*)GetRanksByPositionResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName3, static_cast<Owned_140718EE0*>(pInstance3));
    void* pInstance4 = g_0000000141E0FA98;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance4 = g_0000000141E0FA98;
    }
    void* pName4 = (void*)GetRanksByPositionRangeRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName4, static_cast<Owned_140718EE0*>(pInstance4));
    void* pInstance5 = g_0000000141E0FA78;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance5 = g_0000000141E0FA78;
    }
    void* pName5 = (void*)GetRanksByPositionRangeResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName5, static_cast<Owned_140718EE0*>(pInstance5));
    void* pInstance6 = g_0000000141E0FA88;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance6 = g_0000000141E0FA88;
    }
    void* pName6 = (void*)GetRanksByEntityRangeRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName6, static_cast<Owned_140718EE0*>(pInstance6));
    void* pInstance7 = g_0000000141E0FA68;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance7 = g_0000000141E0FA68;
    }
    void* pName7 = (void*)GetRanksByEntityRangeResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName7, static_cast<Owned_140718EE0*>(pInstance7));
    void* pInstance8 = g_0000000141E0FA80;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance8 = g_0000000141E0FA80;
    }
    void* pName8 = (void*)GetRanksByEntityIdsRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName8, static_cast<Owned_140718EE0*>(pInstance8));
    void* pInstance9 = g_0000000141E0FA70;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance9 = g_0000000141E0FA70;
    }
    void* pName9 = (void*)GetRanksByEntityIdsResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName9, static_cast<Owned_140718EE0*>(pInstance9));
    void* pInstance10 = GetRanksByClubIdRequest_default_instance_;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance10 = GetRanksByClubIdRequest_default_instance_;
    }
    void* pName10 = (void*)GetRanksByClubIdRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName10, static_cast<Owned_140718EE0*>(pInstance10));
    void* pInstance11 = g_0000000141E0FA58;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance11 = g_0000000141E0FA58;
    }
    void* pName11 = (void*)GetRanksByClubIdResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName11, static_cast<Owned_140718EE0*>(pInstance11));
}
