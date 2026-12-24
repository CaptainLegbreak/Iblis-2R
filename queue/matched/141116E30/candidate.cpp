// Registers 22 generated messages' default instances by name, building them on first use.

struct Message;
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

struct Message_141D207F0
{
    static Message* default_instance_;   // 0x0000000141D207F0
};
extern void* UniqueChannelType_default_instance_;   // 0x0000000141D20790
struct Message_141D20818
{
    static Message* default_instance_;   // 0x0000000141D20818
};
struct Message_141D20808
{
    static Message* default_instance_;   // 0x0000000141D20808
};
struct Message_141D207B8
{
    static Message* default_instance_;   // 0x0000000141D207B8
};
struct Message_141D207F8
{
    static Message* default_instance_;   // 0x0000000141D207F8
};
struct Settings_14111CD90
{
    static Settings_14111CD90* default_instance_;   // 0x0000000141D207C0
};
struct Message_14111CE00
{
    static Message_14111CE00* default_instance_;   // 0x0000000141D207D8
};
struct Message_14111DA90
{
    static Message_14111DA90* default_instance_;   // 0x0000000141D207A8
};
struct Message_141D20780
{
    static Message* default_instance_;   // 0x0000000141D20780
};
extern void* SendMessageOptions_default_instance_;   // 0x0000000141D207B0
struct Message_141D20810
{
    static Message* default_instance_;   // 0x0000000141D20810
};
extern void* PublicChannelState_default_instance_;   // 0x0000000141D207A0
struct Object_141122120
{
    static Object_141122120* default_instance_;   // 0x0000000141D20770
};
struct D2Object140BE5870Strc
{
    static D2Object140BE5870Strc* default_instance_;   // 0x0000000141D20800
};
extern void* g_0000000141D20798;   // 0x0000000141D20798
extern void* g_0000000141D20788;   // 0x0000000141D20788
struct Message_141124460
{
    static Message_141124460* default_instance_;   // 0x0000000141D207D0
};
struct Message_141D207E0
{
    static Message* default_instance_;   // 0x0000000141D207E0
};
struct D2Object140BE5890Strc
{
    static D2Object140BE5890Strc* default_instance_;   // 0x0000000141D207E8
};
struct Message1411AB810
{
    static Message1411AB810* default_instance_;   // 0x0000000141D207C8
};
struct Message1411AC380
{
    static Message1411AC380* default_instance_;   // 0x0000000141D20778
};
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ChannelId_descriptor_;   // 0x0000000141E772F8
extern const ::google::protobuf::Descriptor* UniqueChannelType_descriptor_;   // 0x0000000141E77340
extern const ::google::protobuf::Descriptor* RoleAssignment_descriptor_;   // 0x0000000141E773E8
extern const ::google::protobuf::Descriptor* AttributeAssignment_descriptor_;   // 0x0000000141E77450
extern const ::google::protobuf::Descriptor* CreateMemberOptions_descriptor_;   // 0x0000000141E77330
extern const ::google::protobuf::Descriptor* Member_descriptor_;   // 0x0000000141E773F8
extern const ::google::protobuf::Descriptor* CreateChannelOptions_descriptor_;   // 0x0000000141E773E0
extern const ::google::protobuf::Descriptor* PublicChannelType_descriptor_;   // 0x0000000141E77460
extern const ::google::protobuf::Descriptor* GetPublicChannelTypesOptions_descriptor_;   // 0x0000000141E77448
extern const ::google::protobuf::Descriptor* FindChannelOptions_descriptor_;   // 0x0000000141E77310
extern const ::google::protobuf::Descriptor* SendMessageOptions_descriptor_;   // 0x0000000141E77458
extern const ::google::protobuf::Descriptor* ChannelMessage_descriptor_;   // 0x0000000141E77308
extern const ::google::protobuf::Descriptor* PublicChannelState_descriptor_;   // 0x0000000141E77300
extern const ::google::protobuf::Descriptor* Channel_descriptor_;   // 0x0000000141E77440
extern const ::google::protobuf::Descriptor* ChannelDescription_descriptor_;   // 0x0000000141E773F0
extern const ::google::protobuf::Descriptor* ChannelMembershipState_descriptor_;   // 0x0000000141E77320
extern const ::google::protobuf::Descriptor* ChannelSlot_descriptor_;   // 0x0000000141E773A0
extern const ::google::protobuf::Descriptor* SendInvitationOptions_descriptor_;   // 0x0000000141E77468
extern const ::google::protobuf::Descriptor* MemberDescription_descriptor_;   // 0x0000000141E773B0
extern const ::google::protobuf::Descriptor* ChannelInvitation_descriptor_;   // 0x0000000141E77350
extern const ::google::protobuf::Descriptor* SendSuggestionOptions_descriptor_;   // 0x0000000141E77338
extern const ::google::protobuf::Descriptor* Suggestion_descriptor_;   // 0x0000000141E77428

void sub_0000000141116DA0(void* p1, void* p2);   // 0x0000000141116DA0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x0000000141117700
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141116E30
void* sub_0000000141116E30(void* p1, void* p2)
{
    sub_0000000141116DA0(p1, p2);
    void* pRegistry;
    void* pInstance0 = Message_141D207F0::default_instance_;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance0 = Message_141D207F0::default_instance_;
    }
    void* pName0 = (void*)ChannelId_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName0, static_cast<Owned_1406A91E0*>(pInstance0));
    void* pInstance1 = UniqueChannelType_default_instance_;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance1 = UniqueChannelType_default_instance_;
    }
    void* pName1 = (void*)UniqueChannelType_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName1, static_cast<Owned_1406A91E0*>(pInstance1));
    void* pInstance2 = Message_141D20818::default_instance_;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance2 = Message_141D20818::default_instance_;
    }
    void* pName2 = (void*)RoleAssignment_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName2, static_cast<Owned_1406A91E0*>(pInstance2));
    void* pInstance3 = Message_141D20808::default_instance_;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance3 = Message_141D20808::default_instance_;
    }
    void* pName3 = (void*)AttributeAssignment_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName3, static_cast<Owned_1406A91E0*>(pInstance3));
    void* pInstance4 = Message_141D207B8::default_instance_;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance4 = Message_141D207B8::default_instance_;
    }
    void* pName4 = (void*)CreateMemberOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName4, static_cast<Owned_1406A91E0*>(pInstance4));
    void* pInstance5 = Message_141D207F8::default_instance_;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance5 = Message_141D207F8::default_instance_;
    }
    void* pName5 = (void*)Member_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName5, static_cast<Owned_1406A91E0*>(pInstance5));
    void* pInstance6 = Settings_14111CD90::default_instance_;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance6 = Settings_14111CD90::default_instance_;
    }
    void* pName6 = (void*)CreateChannelOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName6, static_cast<Owned_1406A91E0*>(pInstance6));
    void* pInstance7 = Message_14111CE00::default_instance_;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance7 = Message_14111CE00::default_instance_;
    }
    void* pName7 = (void*)PublicChannelType_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName7, static_cast<Owned_1406A91E0*>(pInstance7));
    void* pInstance8 = Message_14111DA90::default_instance_;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance8 = Message_14111DA90::default_instance_;
    }
    void* pName8 = (void*)GetPublicChannelTypesOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName8, static_cast<Owned_1406A91E0*>(pInstance8));
    void* pInstance9 = Message_141D20780::default_instance_;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance9 = Message_141D20780::default_instance_;
    }
    void* pName9 = (void*)FindChannelOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName9, static_cast<Owned_1406A91E0*>(pInstance9));
    void* pInstance10 = SendMessageOptions_default_instance_;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance10 = SendMessageOptions_default_instance_;
    }
    void* pName10 = (void*)SendMessageOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName10, static_cast<Owned_1406A91E0*>(pInstance10));
    void* pInstance11 = Message_141D20810::default_instance_;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance11 = Message_141D20810::default_instance_;
    }
    void* pName11 = (void*)ChannelMessage_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName11, static_cast<Owned_1406A91E0*>(pInstance11));
    void* pInstance12 = PublicChannelState_default_instance_;
    if (!pInstance12)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance12 = PublicChannelState_default_instance_;
    }
    void* pName12 = (void*)PublicChannelState_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName12, static_cast<Owned_1406A91E0*>(pInstance12));
    void* pInstance13 = Object_141122120::default_instance_;
    if (!pInstance13)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance13 = Object_141122120::default_instance_;
    }
    void* pName13 = (void*)Channel_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName13, static_cast<Owned_1406A91E0*>(pInstance13));
    void* pInstance14 = D2Object140BE5870Strc::default_instance_;
    if (!pInstance14)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance14 = D2Object140BE5870Strc::default_instance_;
    }
    void* pName14 = (void*)ChannelDescription_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName14, static_cast<Owned_1406A91E0*>(pInstance14));
    void* pInstance15 = g_0000000141D20798;
    if (!pInstance15)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance15 = g_0000000141D20798;
    }
    void* pName15 = (void*)ChannelMembershipState_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName15, static_cast<Owned_1406A91E0*>(pInstance15));
    void* pInstance16 = g_0000000141D20788;
    if (!pInstance16)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance16 = g_0000000141D20788;
    }
    void* pName16 = (void*)ChannelSlot_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName16, static_cast<Owned_1406A91E0*>(pInstance16));
    void* pInstance17 = Message_141124460::default_instance_;
    if (!pInstance17)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance17 = Message_141124460::default_instance_;
    }
    void* pName17 = (void*)SendInvitationOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName17, static_cast<Owned_1406A91E0*>(pInstance17));
    void* pInstance18 = Message_141D207E0::default_instance_;
    if (!pInstance18)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance18 = Message_141D207E0::default_instance_;
    }
    void* pName18 = (void*)MemberDescription_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName18, static_cast<Owned_1406A91E0*>(pInstance18));
    void* pInstance19 = D2Object140BE5890Strc::default_instance_;
    if (!pInstance19)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance19 = D2Object140BE5890Strc::default_instance_;
    }
    void* pName19 = (void*)ChannelInvitation_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName19, static_cast<Owned_1406A91E0*>(pInstance19));
    void* pInstance20 = Message1411AB810::default_instance_;
    if (!pInstance20)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance20 = Message1411AB810::default_instance_;
    }
    void* pName20 = (void*)SendSuggestionOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName20, static_cast<Owned_1406A91E0*>(pInstance20));
    void* pInstance21 = Message1411AC380::default_instance_;
    if (!pInstance21)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance21 = Message1411AC380::default_instance_;
    }
    void* pName21 = (void*)Suggestion_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName21, static_cast<Owned_1406A91E0*>(pInstance21));
}
