// Registers twelve generated messages' default instances by name, building them on first use.

struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern void* GetRanksRequest_default_instance_;   // 0x0000000141D20848
extern void* g_0000000141D20838;   // 0x0000000141D20838
extern void* GetRanksByPositionRequest_default_instance_;   // 0x0000000141D20840
extern void* g_0000000141D20828;   // 0x0000000141D20828
extern void* g_0000000141D20878;   // 0x0000000141D20878
extern void* g_0000000141D20868;   // 0x0000000141D20868
extern void* g_0000000141D20850;   // 0x0000000141D20850
extern void* g_0000000141D20858;   // 0x0000000141D20858
extern void* g_0000000141D20870;   // 0x0000000141D20870
extern void* g_0000000141D20860;   // 0x0000000141D20860
extern void* GetRanksByClubIdRequest_default_instance_;   // 0x0000000141D20820
extern void* g_0000000141D20830;   // 0x0000000141D20830
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GetRanksRequest_descriptor_;   // 0x0000000141E77510
extern const ::google::protobuf::Descriptor* GetRanksResponse_descriptor_;   // 0x0000000141E774E8
extern const ::google::protobuf::Descriptor* GetRanksByPositionRequest_descriptor_;   // 0x0000000141E77498
extern const ::google::protobuf::Descriptor* GetRanksByPositionResponse_descriptor_;   // 0x0000000141E774A0
extern const ::google::protobuf::Descriptor* GetRanksByPositionRangeRequest_descriptor_;   // 0x0000000141E774D8
extern const ::google::protobuf::Descriptor* GetRanksByPositionRangeResponse_descriptor_;   // 0x0000000141E77520
extern const ::google::protobuf::Descriptor* GetRanksByEntityRangeRequest_descriptor_;   // 0x0000000141E77480
extern const ::google::protobuf::Descriptor* GetRanksByEntityRangeResponse_descriptor_;   // 0x0000000141E77488
extern const ::google::protobuf::Descriptor* GetRanksByEntityIdsRequest_descriptor_;   // 0x0000000141E774F8
extern const ::google::protobuf::Descriptor* GetRanksByEntityIdsResponse_descriptor_;   // 0x0000000141E774F0
extern const ::google::protobuf::Descriptor* GetRanksByClubIdRequest_descriptor_;   // 0x0000000141E77500
extern const ::google::protobuf::Descriptor* GetRanksByClubIdResponse_descriptor_;   // 0x0000000141E774B0

void sub_000000014112ACD0(void* p1, void* p2);   // 0x000000014112ACD0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();   // 0x000000014112B200
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014112AD60
void* sub_000000014112AD60(void* p1, void* p2)
{
    sub_000000014112ACD0(p1, p2);
    void* pRegistry;
    void* pInstance0 = GetRanksRequest_default_instance_;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance0 = GetRanksRequest_default_instance_;
    }
    void* pName0 = (void*)GetRanksRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName0, static_cast<Owned_1406A91E0*>(pInstance0));
    void* pInstance1 = g_0000000141D20838;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance1 = g_0000000141D20838;
    }
    void* pName1 = (void*)GetRanksResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName1, static_cast<Owned_1406A91E0*>(pInstance1));
    void* pInstance2 = GetRanksByPositionRequest_default_instance_;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance2 = GetRanksByPositionRequest_default_instance_;
    }
    void* pName2 = (void*)GetRanksByPositionRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName2, static_cast<Owned_1406A91E0*>(pInstance2));
    void* pInstance3 = g_0000000141D20828;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance3 = g_0000000141D20828;
    }
    void* pName3 = (void*)GetRanksByPositionResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName3, static_cast<Owned_1406A91E0*>(pInstance3));
    void* pInstance4 = g_0000000141D20878;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance4 = g_0000000141D20878;
    }
    void* pName4 = (void*)GetRanksByPositionRangeRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName4, static_cast<Owned_1406A91E0*>(pInstance4));
    void* pInstance5 = g_0000000141D20868;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance5 = g_0000000141D20868;
    }
    void* pName5 = (void*)GetRanksByPositionRangeResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName5, static_cast<Owned_1406A91E0*>(pInstance5));
    void* pInstance6 = g_0000000141D20850;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance6 = g_0000000141D20850;
    }
    void* pName6 = (void*)GetRanksByEntityRangeRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName6, static_cast<Owned_1406A91E0*>(pInstance6));
    void* pInstance7 = g_0000000141D20858;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance7 = g_0000000141D20858;
    }
    void* pName7 = (void*)GetRanksByEntityRangeResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName7, static_cast<Owned_1406A91E0*>(pInstance7));
    void* pInstance8 = g_0000000141D20870;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance8 = g_0000000141D20870;
    }
    void* pName8 = (void*)GetRanksByEntityIdsRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName8, static_cast<Owned_1406A91E0*>(pInstance8));
    void* pInstance9 = g_0000000141D20860;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance9 = g_0000000141D20860;
    }
    void* pName9 = (void*)GetRanksByEntityIdsResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName9, static_cast<Owned_1406A91E0*>(pInstance9));
    void* pInstance10 = GetRanksByClubIdRequest_default_instance_;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance10 = GetRanksByClubIdRequest_default_instance_;
    }
    void* pName10 = (void*)GetRanksByClubIdRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName10, static_cast<Owned_1406A91E0*>(pInstance10));
    void* pInstance11 = g_0000000141D20830;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_service_2eproto();
        pInstance11 = g_0000000141D20830;
    }
    void* pName11 = (void*)GetRanksByClubIdResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName11, static_cast<Owned_1406A91E0*>(pInstance11));
}
