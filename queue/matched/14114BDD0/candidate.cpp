// Registers 13 generated messages' default instances by name, building them on first use.

struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern void* g_0000000141D209E0;   // 0x0000000141D209E0
extern void* g_0000000141D209C8;   // 0x0000000141D209C8
extern void* g_0000000141D20A18;   // 0x0000000141D20A18
extern void* g_0000000141D20A10;   // 0x0000000141D20A10
extern void* g_0000000141D20A08;   // 0x0000000141D20A08
struct Message_14114F550
{
    static Message_14114F550* default_instance_;   // 0x0000000141D20A28
};
extern void* g_0000000141D209F8;   // 0x0000000141D209F8
extern void* g_0000000141D209D0;   // 0x0000000141D209D0
extern void* g_0000000141D20A20;   // 0x0000000141D20A20
extern void* g_0000000141D209F0;   // 0x0000000141D209F0
extern void* g_0000000141D20A00;   // 0x0000000141D20A00
extern void* g_0000000141D209E8;   // 0x0000000141D209E8
extern void* g_0000000141D209D8;   // 0x0000000141D209D8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SendInvitationTarget_descriptor_;   // 0x0000000141E77850
extern const ::google::protobuf::Descriptor* SendInvitationOptions_descriptor_;   // 0x0000000141E778C8
extern const ::google::protobuf::Descriptor* AcceptInvitationOptions_descriptor_;   // 0x0000000141E777F8
extern const ::google::protobuf::Descriptor* GetFriendsOptions_descriptor_;   // 0x0000000141E77898
extern const ::google::protobuf::Descriptor* UserDescription_descriptor_;   // 0x0000000141E77868
extern const ::google::protobuf::Descriptor* ReceivedInvitation_descriptor_;   // 0x0000000141E77840
extern const ::google::protobuf::Descriptor* SentInvitation_descriptor_;   // 0x0000000141E77838
extern const ::google::protobuf::Descriptor* RemovedInvitationAssignment_descriptor_;   // 0x0000000141E77830
extern const ::google::protobuf::Descriptor* RemovedFriendAssignment_descriptor_;   // 0x0000000141E77828
extern const ::google::protobuf::Descriptor* UpdateFriendStateOptions_descriptor_;   // 0x0000000141E77858
extern const ::google::protobuf::Descriptor* Friend_descriptor_;   // 0x0000000141E778B8
extern const ::google::protobuf::Descriptor* FriendStateAssignment_descriptor_;   // 0x0000000141E778C0
extern const ::google::protobuf::Descriptor* FriendOfFriend_descriptor_;   // 0x0000000141E77848

void sub_000000014114BD40(void* p1, void* p2);   // 0x000000014114BD40
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();   // 0x000000014114C310
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014114BDD0
void* sub_000000014114BDD0(void* p1, void* p2)
{
    sub_000000014114BD40(p1, p2);
    void* pRegistry;
    void* pInstance0 = g_0000000141D209E0;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance0 = g_0000000141D209E0;
    }
    void* pName0 = (void*)SendInvitationTarget_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName0, static_cast<Owned_1406A91E0*>(pInstance0));
    void* pInstance1 = g_0000000141D209C8;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance1 = g_0000000141D209C8;
    }
    void* pName1 = (void*)SendInvitationOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName1, static_cast<Owned_1406A91E0*>(pInstance1));
    void* pInstance2 = g_0000000141D20A18;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance2 = g_0000000141D20A18;
    }
    void* pName2 = (void*)AcceptInvitationOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName2, static_cast<Owned_1406A91E0*>(pInstance2));
    void* pInstance3 = g_0000000141D20A10;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance3 = g_0000000141D20A10;
    }
    void* pName3 = (void*)GetFriendsOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName3, static_cast<Owned_1406A91E0*>(pInstance3));
    void* pInstance4 = g_0000000141D20A08;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance4 = g_0000000141D20A08;
    }
    void* pName4 = (void*)UserDescription_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName4, static_cast<Owned_1406A91E0*>(pInstance4));
    void* pInstance5 = Message_14114F550::default_instance_;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance5 = Message_14114F550::default_instance_;
    }
    void* pName5 = (void*)ReceivedInvitation_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName5, static_cast<Owned_1406A91E0*>(pInstance5));
    void* pInstance6 = g_0000000141D209F8;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance6 = g_0000000141D209F8;
    }
    void* pName6 = (void*)SentInvitation_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName6, static_cast<Owned_1406A91E0*>(pInstance6));
    void* pInstance7 = g_0000000141D209D0;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance7 = g_0000000141D209D0;
    }
    void* pName7 = (void*)RemovedInvitationAssignment_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName7, static_cast<Owned_1406A91E0*>(pInstance7));
    void* pInstance8 = g_0000000141D20A20;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance8 = g_0000000141D20A20;
    }
    void* pName8 = (void*)RemovedFriendAssignment_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName8, static_cast<Owned_1406A91E0*>(pInstance8));
    void* pInstance9 = g_0000000141D209F0;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance9 = g_0000000141D209F0;
    }
    void* pName9 = (void*)UpdateFriendStateOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName9, static_cast<Owned_1406A91E0*>(pInstance9));
    void* pInstance10 = g_0000000141D20A00;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance10 = g_0000000141D20A00;
    }
    void* pName10 = (void*)Friend_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName10, static_cast<Owned_1406A91E0*>(pInstance10));
    void* pInstance11 = g_0000000141D209E8;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance11 = g_0000000141D209E8;
    }
    void* pName11 = (void*)FriendStateAssignment_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName11, static_cast<Owned_1406A91E0*>(pInstance11));
    void* pInstance12 = g_0000000141D209D8;
    if (!pInstance12)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_types_2eproto();
        pInstance12 = g_0000000141D209D8;
    }
    void* pName12 = (void*)FriendOfFriend_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName12, static_cast<Owned_1406A91E0*>(pInstance12));
}
