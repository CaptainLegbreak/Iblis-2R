// Registers 19 generated messages' default instances by name, building them on first use.

struct Message;
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

struct Message_14123C360;
extern Message_14123C360* g_0000000141E10098;   // 0x0000000141E10098
extern Message_14123C360* g_0000000141E10040;   // 0x0000000141E10040
extern Message_14123C360* g_0000000141E100B8;   // 0x0000000141E100B8
extern Message_14123C360* g_0000000141E10068;   // 0x0000000141E10068
extern Message_14123C360* g_0000000141E10090;   // 0x0000000141E10090
extern Message_14123C360* g_0000000141E100C0;   // 0x0000000141E100C0
struct Request_141113D20
{
    static Message* default_instance_;   // 0x0000000141E10038
};
extern Message_14123C360* g_0000000141E10050;   // 0x0000000141E10050
extern Message_14123C360* g_0000000141E10070;   // 0x0000000141E10070
extern Message_14123C360* g_0000000141E10048;   // 0x0000000141E10048
extern Message_14123C360* g_0000000141E10060;   // 0x0000000141E10060
extern Message_14123C360* g_0000000141E10078;   // 0x0000000141E10078
struct Message_141E10030
{
    static Message* default_instance_;   // 0x0000000141E10030
};
extern Message_14123C360* g_0000000141E10058;   // 0x0000000141E10058
extern Message_14123C360* g_0000000141E10088;   // 0x0000000141E10088
struct Message_141E100A8
{
    static Message* default_instance_;   // 0x0000000141E100A8
};
extern Message_14123C360* g_0000000141E10080;   // 0x0000000141E10080
extern Message_14123C360* g_0000000141E100B0;   // 0x0000000141E100B0
struct Message_141E100A0
{
    static Message* default_instance_;   // 0x0000000141E100A0
};
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F67468
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F67378
extern const ::google::protobuf::Descriptor* GetSentInvitationsRequest_descriptor_;   // 0x0000000141F67410
extern const ::google::protobuf::Descriptor* GetSentInvitationsResponse_descriptor_;   // 0x0000000141F67428
extern const ::google::protobuf::Descriptor* GetReceivedInvitationsRequest_descriptor_;   // 0x0000000141F673C8
extern const ::google::protobuf::Descriptor* GetReceivedInvitationsResponse_descriptor_;   // 0x0000000141F67408
extern const ::google::protobuf::Descriptor* GetFriendsRequest_descriptor_;   // 0x0000000141F67380
extern const ::google::protobuf::Descriptor* GetFriendsResponse_descriptor_;   // 0x0000000141F67388
extern const ::google::protobuf::Descriptor* IsFriendRequest_descriptor_;   // 0x0000000141F673B8
extern const ::google::protobuf::Descriptor* IsFriendResponse_descriptor_;   // 0x0000000141F673F8
extern const ::google::protobuf::Descriptor* ViewFriendsRequest_descriptor_;   // 0x0000000141F67498
extern const ::google::protobuf::Descriptor* ViewFriendsResponse_descriptor_;   // 0x0000000141F67420
extern const ::google::protobuf::Descriptor* SendInvitationRequest_descriptor_;   // 0x0000000141F67440
extern const ::google::protobuf::Descriptor* RevokeInvitationRequest_descriptor_;   // 0x0000000141F67438
extern const ::google::protobuf::Descriptor* RevokeAllInvitationsRequest_descriptor_;   // 0x0000000141F67448
extern const ::google::protobuf::Descriptor* AcceptInvitationRequest_descriptor_;   // 0x0000000141F673D0
extern const ::google::protobuf::Descriptor* IgnoreInvitationRequest_descriptor_;   // 0x0000000141F67490
extern const ::google::protobuf::Descriptor* RemoveFriendRequest_descriptor_;   // 0x0000000141F673A8
extern const ::google::protobuf::Descriptor* UpdateFriendStateRequest_descriptor_;   // 0x0000000141F67488

void sub_000000014123BF00(void* p1, void* p2);   // 0x000000014123BF00
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();   // 0x000000014123C6C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014123BF90
void* sub_000000014123BF90(void* p1, void* p2)
{
    sub_000000014123BF00(p1, p2);
    void* pRegistry;
    void* pInstance0 = (void*)g_0000000141E10098;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance0 = (void*)g_0000000141E10098;
    }
    void* pName0 = (void*)SubscribeRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName0, static_cast<Owned_140718EE0*>(pInstance0));
    void* pInstance1 = (void*)g_0000000141E10040;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance1 = (void*)g_0000000141E10040;
    }
    void* pName1 = (void*)UnsubscribeRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName1, static_cast<Owned_140718EE0*>(pInstance1));
    void* pInstance2 = (void*)g_0000000141E100B8;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance2 = (void*)g_0000000141E100B8;
    }
    void* pName2 = (void*)GetSentInvitationsRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName2, static_cast<Owned_140718EE0*>(pInstance2));
    void* pInstance3 = (void*)g_0000000141E10068;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance3 = (void*)g_0000000141E10068;
    }
    void* pName3 = (void*)GetSentInvitationsResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName3, static_cast<Owned_140718EE0*>(pInstance3));
    void* pInstance4 = (void*)g_0000000141E10090;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance4 = (void*)g_0000000141E10090;
    }
    void* pName4 = (void*)GetReceivedInvitationsRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName4, static_cast<Owned_140718EE0*>(pInstance4));
    void* pInstance5 = (void*)g_0000000141E100C0;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance5 = (void*)g_0000000141E100C0;
    }
    void* pName5 = (void*)GetReceivedInvitationsResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName5, static_cast<Owned_140718EE0*>(pInstance5));
    void* pInstance6 = Request_141113D20::default_instance_;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance6 = Request_141113D20::default_instance_;
    }
    void* pName6 = (void*)GetFriendsRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName6, static_cast<Owned_140718EE0*>(pInstance6));
    void* pInstance7 = (void*)g_0000000141E10050;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance7 = (void*)g_0000000141E10050;
    }
    void* pName7 = (void*)GetFriendsResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName7, static_cast<Owned_140718EE0*>(pInstance7));
    void* pInstance8 = (void*)g_0000000141E10070;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance8 = (void*)g_0000000141E10070;
    }
    void* pName8 = (void*)IsFriendRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName8, static_cast<Owned_140718EE0*>(pInstance8));
    void* pInstance9 = (void*)g_0000000141E10048;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance9 = (void*)g_0000000141E10048;
    }
    void* pName9 = (void*)IsFriendResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName9, static_cast<Owned_140718EE0*>(pInstance9));
    void* pInstance10 = (void*)g_0000000141E10060;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance10 = (void*)g_0000000141E10060;
    }
    void* pName10 = (void*)ViewFriendsRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName10, static_cast<Owned_140718EE0*>(pInstance10));
    void* pInstance11 = (void*)g_0000000141E10078;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance11 = (void*)g_0000000141E10078;
    }
    void* pName11 = (void*)ViewFriendsResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName11, static_cast<Owned_140718EE0*>(pInstance11));
    void* pInstance12 = Message_141E10030::default_instance_;
    if (!pInstance12)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance12 = Message_141E10030::default_instance_;
    }
    void* pName12 = (void*)SendInvitationRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName12, static_cast<Owned_140718EE0*>(pInstance12));
    void* pInstance13 = (void*)g_0000000141E10058;
    if (!pInstance13)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance13 = (void*)g_0000000141E10058;
    }
    void* pName13 = (void*)RevokeInvitationRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName13, static_cast<Owned_140718EE0*>(pInstance13));
    void* pInstance14 = (void*)g_0000000141E10088;
    if (!pInstance14)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance14 = (void*)g_0000000141E10088;
    }
    void* pName14 = (void*)RevokeAllInvitationsRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName14, static_cast<Owned_140718EE0*>(pInstance14));
    void* pInstance15 = Message_141E100A8::default_instance_;
    if (!pInstance15)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance15 = Message_141E100A8::default_instance_;
    }
    void* pName15 = (void*)AcceptInvitationRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName15, static_cast<Owned_140718EE0*>(pInstance15));
    void* pInstance16 = (void*)g_0000000141E10080;
    if (!pInstance16)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance16 = (void*)g_0000000141E10080;
    }
    void* pName16 = (void*)IgnoreInvitationRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName16, static_cast<Owned_140718EE0*>(pInstance16));
    void* pInstance17 = (void*)g_0000000141E100B0;
    if (!pInstance17)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance17 = (void*)g_0000000141E100B0;
    }
    void* pName17 = (void*)RemoveFriendRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName17, static_cast<Owned_140718EE0*>(pInstance17));
    void* pInstance18 = Message_141E100A0::default_instance_;
    if (!pInstance18)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_service_2eproto();
        pInstance18 = Message_141E100A0::default_instance_;
    }
    void* pName18 = (void*)UpdateFriendStateRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName18, static_cast<Owned_140718EE0*>(pInstance18));
}
