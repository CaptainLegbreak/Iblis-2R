// Registers 19 generated messages' default instances by name, building them on first use.

struct Message;
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

struct Message_1411B7AF0;
extern Message_1411B7AF0* g_0000000141D20E38;   // 0x0000000141D20E38
extern Message_1411B7AF0* g_0000000141D20E70;   // 0x0000000141D20E70
extern Message_1411B7AF0* g_0000000141D20E20;   // 0x0000000141D20E20
extern Message_1411B7AF0* g_0000000141D20E10;   // 0x0000000141D20E10
extern Message_1411B7AF0* g_0000000141D20E40;   // 0x0000000141D20E40
extern Message_1411B7AF0* g_0000000141D20E28;   // 0x0000000141D20E28
struct Request_14108F8F0
{
    static Message* default_instance_;   // 0x0000000141D20E78
};
extern Message_1411B7AF0* g_0000000141D20E80;   // 0x0000000141D20E80
extern Message_1411B7AF0* g_0000000141D20E58;   // 0x0000000141D20E58
extern Message_1411B7AF0* g_0000000141D20E88;   // 0x0000000141D20E88
extern Message_1411B7AF0* g_0000000141D20E90;   // 0x0000000141D20E90
extern Message_1411B7AF0* g_0000000141D20E18;   // 0x0000000141D20E18
struct Message_141D20E08
{
    static Message* default_instance_;   // 0x0000000141D20E08
};
extern Message_1411B7AF0* g_0000000141D20E98;   // 0x0000000141D20E98
extern Message_1411B7AF0* g_0000000141D20E30;   // 0x0000000141D20E30
struct Message_141D20E50
{
    static Message* default_instance_;   // 0x0000000141D20E50
};
extern Message_1411B7AF0* g_0000000141D20E60;   // 0x0000000141D20E60
extern Message_1411B7AF0* g_0000000141D20E68;   // 0x0000000141D20E68
struct Message_141D20E48
{
    static Message* default_instance_;   // 0x0000000141D20E48
};
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E781F8
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E78108
extern const ::google::protobuf::Descriptor* GetSentInvitationsRequest_descriptor_;   // 0x0000000141E781A0
extern const ::google::protobuf::Descriptor* GetSentInvitationsResponse_descriptor_;   // 0x0000000141E781B8
extern const ::google::protobuf::Descriptor* GetReceivedInvitationsRequest_descriptor_;   // 0x0000000141E78158
extern const ::google::protobuf::Descriptor* GetReceivedInvitationsResponse_descriptor_;   // 0x0000000141E78198
extern const ::google::protobuf::Descriptor* GetFriendsRequest_descriptor_;   // 0x0000000141E78110
extern const ::google::protobuf::Descriptor* GetFriendsResponse_descriptor_;   // 0x0000000141E78118
extern const ::google::protobuf::Descriptor* IsFriendRequest_descriptor_;   // 0x0000000141E78148
extern const ::google::protobuf::Descriptor* IsFriendResponse_descriptor_;   // 0x0000000141E78188
extern const ::google::protobuf::Descriptor* ViewFriendsRequest_descriptor_;   // 0x0000000141E78228
extern const ::google::protobuf::Descriptor* ViewFriendsResponse_descriptor_;   // 0x0000000141E781B0
extern const ::google::protobuf::Descriptor* SendInvitationRequest_descriptor_;   // 0x0000000141E781D0
extern const ::google::protobuf::Descriptor* RevokeInvitationRequest_descriptor_;   // 0x0000000141E781C8
extern const ::google::protobuf::Descriptor* RevokeAllInvitationsRequest_descriptor_;   // 0x0000000141E781D8
extern const ::google::protobuf::Descriptor* AcceptInvitationRequest_descriptor_;   // 0x0000000141E78160
extern const ::google::protobuf::Descriptor* IgnoreInvitationRequest_descriptor_;   // 0x0000000141E78220
extern const ::google::protobuf::Descriptor* RemoveFriendRequest_descriptor_;   // 0x0000000141E78138
extern const ::google::protobuf::Descriptor* UpdateFriendStateRequest_descriptor_;   // 0x0000000141E78218

void sub_00000001411B7690(void* p1, void* p2);   // 0x00000001411B7690
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();   // 0x00000001411B7E50
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411B7720
void* sub_00000001411B7720(void* p1, void* p2)
{
    sub_00000001411B7690(p1, p2);
    void* pRegistry;
    void* pInstance0 = (void*)g_0000000141D20E38;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance0 = (void*)g_0000000141D20E38;
    }
    void* pName0 = (void*)SubscribeRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName0, static_cast<Owned_1406A91E0*>(pInstance0));
    void* pInstance1 = (void*)g_0000000141D20E70;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance1 = (void*)g_0000000141D20E70;
    }
    void* pName1 = (void*)UnsubscribeRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName1, static_cast<Owned_1406A91E0*>(pInstance1));
    void* pInstance2 = (void*)g_0000000141D20E20;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance2 = (void*)g_0000000141D20E20;
    }
    void* pName2 = (void*)GetSentInvitationsRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName2, static_cast<Owned_1406A91E0*>(pInstance2));
    void* pInstance3 = (void*)g_0000000141D20E10;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance3 = (void*)g_0000000141D20E10;
    }
    void* pName3 = (void*)GetSentInvitationsResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName3, static_cast<Owned_1406A91E0*>(pInstance3));
    void* pInstance4 = (void*)g_0000000141D20E40;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance4 = (void*)g_0000000141D20E40;
    }
    void* pName4 = (void*)GetReceivedInvitationsRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName4, static_cast<Owned_1406A91E0*>(pInstance4));
    void* pInstance5 = (void*)g_0000000141D20E28;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance5 = (void*)g_0000000141D20E28;
    }
    void* pName5 = (void*)GetReceivedInvitationsResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName5, static_cast<Owned_1406A91E0*>(pInstance5));
    void* pInstance6 = Request_14108F8F0::default_instance_;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance6 = Request_14108F8F0::default_instance_;
    }
    void* pName6 = (void*)GetFriendsRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName6, static_cast<Owned_1406A91E0*>(pInstance6));
    void* pInstance7 = (void*)g_0000000141D20E80;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance7 = (void*)g_0000000141D20E80;
    }
    void* pName7 = (void*)GetFriendsResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName7, static_cast<Owned_1406A91E0*>(pInstance7));
    void* pInstance8 = (void*)g_0000000141D20E58;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance8 = (void*)g_0000000141D20E58;
    }
    void* pName8 = (void*)IsFriendRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName8, static_cast<Owned_1406A91E0*>(pInstance8));
    void* pInstance9 = (void*)g_0000000141D20E88;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance9 = (void*)g_0000000141D20E88;
    }
    void* pName9 = (void*)IsFriendResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName9, static_cast<Owned_1406A91E0*>(pInstance9));
    void* pInstance10 = (void*)g_0000000141D20E90;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance10 = (void*)g_0000000141D20E90;
    }
    void* pName10 = (void*)ViewFriendsRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName10, static_cast<Owned_1406A91E0*>(pInstance10));
    void* pInstance11 = (void*)g_0000000141D20E18;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance11 = (void*)g_0000000141D20E18;
    }
    void* pName11 = (void*)ViewFriendsResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName11, static_cast<Owned_1406A91E0*>(pInstance11));
    void* pInstance12 = Message_141D20E08::default_instance_;
    if (!pInstance12)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance12 = Message_141D20E08::default_instance_;
    }
    void* pName12 = (void*)SendInvitationRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName12, static_cast<Owned_1406A91E0*>(pInstance12));
    void* pInstance13 = (void*)g_0000000141D20E98;
    if (!pInstance13)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance13 = (void*)g_0000000141D20E98;
    }
    void* pName13 = (void*)RevokeInvitationRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName13, static_cast<Owned_1406A91E0*>(pInstance13));
    void* pInstance14 = (void*)g_0000000141D20E30;
    if (!pInstance14)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance14 = (void*)g_0000000141D20E30;
    }
    void* pName14 = (void*)RevokeAllInvitationsRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName14, static_cast<Owned_1406A91E0*>(pInstance14));
    void* pInstance15 = Message_141D20E50::default_instance_;
    if (!pInstance15)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance15 = Message_141D20E50::default_instance_;
    }
    void* pName15 = (void*)AcceptInvitationRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName15, static_cast<Owned_1406A91E0*>(pInstance15));
    void* pInstance16 = (void*)g_0000000141D20E60;
    if (!pInstance16)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance16 = (void*)g_0000000141D20E60;
    }
    void* pName16 = (void*)IgnoreInvitationRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName16, static_cast<Owned_1406A91E0*>(pInstance16));
    void* pInstance17 = (void*)g_0000000141D20E68;
    if (!pInstance17)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance17 = (void*)g_0000000141D20E68;
    }
    void* pName17 = (void*)RemoveFriendRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName17, static_cast<Owned_1406A91E0*>(pInstance17));
    void* pInstance18 = Message_141D20E48::default_instance_;
    if (!pInstance18)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance18 = Message_141D20E48::default_instance_;
    }
    void* pName18 = (void*)UpdateFriendStateRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName18, static_cast<Owned_1406A91E0*>(pInstance18));
}
