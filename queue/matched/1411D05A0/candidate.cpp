// Registers 13 generated messages' default instances by name, building them on first use.

struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern void* g_0000000141E0FBF8;   // 0x0000000141E0FBF8
extern void* g_0000000141E0FC18;   // 0x0000000141E0FC18
extern void* g_0000000141E0FC08;   // 0x0000000141E0FC08
extern void* g_0000000141E0FC48;   // 0x0000000141E0FC48
extern void* g_0000000141E0FC00;   // 0x0000000141E0FC00
struct Message_1411D3D20
{
    static Message_1411D3D20* default_instance_;   // 0x0000000141E0FBF0
};
extern void* g_0000000141E0FC40;   // 0x0000000141E0FC40
extern void* g_0000000141E0FC10;   // 0x0000000141E0FC10
extern void* g_0000000141E0FC30;   // 0x0000000141E0FC30
extern void* g_0000000141E0FC38;   // 0x0000000141E0FC38
extern void* g_0000000141E0FC50;   // 0x0000000141E0FC50
extern void* g_0000000141E0FC20;   // 0x0000000141E0FC20
extern void* g_0000000141E0FC28;   // 0x0000000141E0FC28
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SendInvitationTarget_descriptor_;   // 0x0000000141F66AC0
extern const ::google::protobuf::Descriptor* SendInvitationOptions_descriptor_;   // 0x0000000141F66B38
extern const ::google::protobuf::Descriptor* AcceptInvitationOptions_descriptor_;   // 0x0000000141F66A68
extern const ::google::protobuf::Descriptor* GetFriendsOptions_descriptor_;   // 0x0000000141F66B08
extern const ::google::protobuf::Descriptor* UserDescription_descriptor_;   // 0x0000000141F66AD8
extern const ::google::protobuf::Descriptor* ReceivedInvitation_descriptor_;   // 0x0000000141F66AB0
extern const ::google::protobuf::Descriptor* SentInvitation_descriptor_;   // 0x0000000141F66AA8
extern const ::google::protobuf::Descriptor* RemovedInvitationAssignment_descriptor_;   // 0x0000000141F66AA0
extern const ::google::protobuf::Descriptor* RemovedFriendAssignment_descriptor_;   // 0x0000000141F66A98
extern const ::google::protobuf::Descriptor* UpdateFriendStateOptions_descriptor_;   // 0x0000000141F66AC8
extern const ::google::protobuf::Descriptor* Friend_descriptor_;   // 0x0000000141F66B28
extern const ::google::protobuf::Descriptor* FriendStateAssignment_descriptor_;   // 0x0000000141F66B30
extern const ::google::protobuf::Descriptor* FriendOfFriend_descriptor_;   // 0x0000000141F66AB8

void sub_00000001411D0510(void* p1, void* p2);   // 0x00000001411D0510
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();   // 0x00000001411D0AE0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411D05A0
void* sub_00000001411D05A0(void* p1, void* p2)
{
    sub_00000001411D0510(p1, p2);
    void* pRegistry;
    void* pInstance0 = g_0000000141E0FBF8;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance0 = g_0000000141E0FBF8;
    }
    void* pName0 = (void*)SendInvitationTarget_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName0, static_cast<Owned_140718EE0*>(pInstance0));
    void* pInstance1 = g_0000000141E0FC18;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance1 = g_0000000141E0FC18;
    }
    void* pName1 = (void*)SendInvitationOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName1, static_cast<Owned_140718EE0*>(pInstance1));
    void* pInstance2 = g_0000000141E0FC08;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance2 = g_0000000141E0FC08;
    }
    void* pName2 = (void*)AcceptInvitationOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName2, static_cast<Owned_140718EE0*>(pInstance2));
    void* pInstance3 = g_0000000141E0FC48;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance3 = g_0000000141E0FC48;
    }
    void* pName3 = (void*)GetFriendsOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName3, static_cast<Owned_140718EE0*>(pInstance3));
    void* pInstance4 = g_0000000141E0FC00;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance4 = g_0000000141E0FC00;
    }
    void* pName4 = (void*)UserDescription_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName4, static_cast<Owned_140718EE0*>(pInstance4));
    void* pInstance5 = Message_1411D3D20::default_instance_;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance5 = Message_1411D3D20::default_instance_;
    }
    void* pName5 = (void*)ReceivedInvitation_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName5, static_cast<Owned_140718EE0*>(pInstance5));
    void* pInstance6 = g_0000000141E0FC40;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance6 = g_0000000141E0FC40;
    }
    void* pName6 = (void*)SentInvitation_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName6, static_cast<Owned_140718EE0*>(pInstance6));
    void* pInstance7 = g_0000000141E0FC10;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance7 = g_0000000141E0FC10;
    }
    void* pName7 = (void*)RemovedInvitationAssignment_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName7, static_cast<Owned_140718EE0*>(pInstance7));
    void* pInstance8 = g_0000000141E0FC30;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance8 = g_0000000141E0FC30;
    }
    void* pName8 = (void*)RemovedFriendAssignment_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName8, static_cast<Owned_140718EE0*>(pInstance8));
    void* pInstance9 = g_0000000141E0FC38;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance9 = g_0000000141E0FC38;
    }
    void* pName9 = (void*)UpdateFriendStateOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName9, static_cast<Owned_140718EE0*>(pInstance9));
    void* pInstance10 = g_0000000141E0FC50;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance10 = g_0000000141E0FC50;
    }
    void* pName10 = (void*)Friend_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName10, static_cast<Owned_140718EE0*>(pInstance10));
    void* pInstance11 = g_0000000141E0FC20;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance11 = g_0000000141E0FC20;
    }
    void* pName11 = (void*)FriendStateAssignment_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName11, static_cast<Owned_140718EE0*>(pInstance11));
    void* pInstance12 = g_0000000141E0FC28;
    if (!pInstance12)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance12 = g_0000000141E0FC28;
    }
    void* pName12 = (void*)FriendOfFriend_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName12, static_cast<Owned_140718EE0*>(pInstance12));
}
