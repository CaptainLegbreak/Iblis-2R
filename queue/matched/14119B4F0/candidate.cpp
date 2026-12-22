// Registers 22 generated messages' default instances by name, building them on first use.

struct Message;
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

struct Message_141E0F9B8
{
    static Message* default_instance_;   // 0x0000000141E0F9B8
};
extern void* UniqueChannelType_default_instance_;   // 0x0000000141E0FA00
struct Message_141E0F9C8
{
    static Message* default_instance_;   // 0x0000000141E0F9C8
};
struct Message_141E0F9D8
{
    static Message* default_instance_;   // 0x0000000141E0F9D8
};
struct Message_141E0FA38
{
    static Message* default_instance_;   // 0x0000000141E0FA38
};
struct Message_141E0F9B0
{
    static Message* default_instance_;   // 0x0000000141E0F9B0
};
struct Settings_1411A1450
{
    static Settings_1411A1450* default_instance_;   // 0x0000000141E0FA20
};
struct Message_1411A14C0
{
    static Message_1411A14C0* default_instance_;   // 0x0000000141E0F998
};
struct Message_1411A2150
{
    static Message_1411A2150* default_instance_;   // 0x0000000141E0FA30
};
struct Message_141E0FA08
{
    static Message* default_instance_;   // 0x0000000141E0FA08
};
extern void* SendMessageOptions_default_instance_;   // 0x0000000141E0FA10
struct Message_141E0F9D0
{
    static Message* default_instance_;   // 0x0000000141E0F9D0
};
extern void* PublicChannelState_default_instance_;   // 0x0000000141E0FA28
struct Object_1411A67E0
{
    static Object_1411A67E0* default_instance_;   // 0x0000000141E0F9E0
};
struct D2Object140C60C80Strc
{
    static D2Object140C60C80Strc* default_instance_;   // 0x0000000141E0F9C0
};
extern void* g_0000000141E0F9F8;   // 0x0000000141E0F9F8
extern void* g_0000000141E0F9F0;   // 0x0000000141E0F9F0
struct Message_1411A8B20
{
    static Message_1411A8B20* default_instance_;   // 0x0000000141E0FA40
};
struct Message_141E0F9A0
{
    static Message* default_instance_;   // 0x0000000141E0F9A0
};
struct D2Object140C60CA0Strc
{
    static D2Object140C60CA0Strc* default_instance_;   // 0x0000000141E0F9A8
};
struct Message1411AB810
{
    static Message1411AB810* default_instance_;   // 0x0000000141E0FA18
};
struct Message1411AC380
{
    static Message1411AC380* default_instance_;   // 0x0000000141E0F9E8
};
extern void* ChannelId_descriptor_;   // 0x0000000141F66568
extern void* UniqueChannelType_descriptor_;   // 0x0000000141F665B0
extern void* RoleAssignment_descriptor_;   // 0x0000000141F66658
extern void* AttributeAssignment_descriptor_;   // 0x0000000141F666C0
extern void* CreateMemberOptions_descriptor_;   // 0x0000000141F665A0
extern void* Member_descriptor_;   // 0x0000000141F66668
extern void* CreateChannelOptions_descriptor_;   // 0x0000000141F66650
extern void* PublicChannelType_descriptor_;   // 0x0000000141F666D0
extern void* GetPublicChannelTypesOptions_descriptor_;   // 0x0000000141F666B8
extern void* FindChannelOptions_descriptor_;   // 0x0000000141F66580
extern void* SendMessageOptions_descriptor_;   // 0x0000000141F666C8
extern void* ChannelMessage_descriptor_;   // 0x0000000141F66578
extern void* PublicChannelState_descriptor_;   // 0x0000000141F66570
extern void* Channel_descriptor_;   // 0x0000000141F666B0
extern void* ChannelDescription_descriptor_;   // 0x0000000141F66660
extern void* ChannelMembershipState_descriptor_;   // 0x0000000141F66590
extern void* ChannelSlot_descriptor_;   // 0x0000000141F66610
extern void* SendInvitationOptions_descriptor_;   // 0x0000000141F666D8
extern void* MemberDescription_descriptor_;   // 0x0000000141F66620
extern void* ChannelInvitation_descriptor_;   // 0x0000000141F665C0
extern void* SendSuggestionOptions_descriptor_;   // 0x0000000141F665A8
extern void* Suggestion_descriptor_;   // 0x0000000141F66698

void sub_000000014119B460(void* p1, void* p2);   // 0x000000014119B460
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();   // 0x000000014119BDC0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014119B4F0
void* sub_000000014119B4F0(void* p1, void* p2)
{
    sub_000000014119B460(p1, p2);
    void* pRegistry;
    void* pInstance0 = Message_141E0F9B8::default_instance_;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance0 = Message_141E0F9B8::default_instance_;
    }
    void* pName0 = ChannelId_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName0, static_cast<Owned_140718EE0*>(pInstance0));
    void* pInstance1 = UniqueChannelType_default_instance_;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance1 = UniqueChannelType_default_instance_;
    }
    void* pName1 = UniqueChannelType_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName1, static_cast<Owned_140718EE0*>(pInstance1));
    void* pInstance2 = Message_141E0F9C8::default_instance_;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance2 = Message_141E0F9C8::default_instance_;
    }
    void* pName2 = RoleAssignment_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName2, static_cast<Owned_140718EE0*>(pInstance2));
    void* pInstance3 = Message_141E0F9D8::default_instance_;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance3 = Message_141E0F9D8::default_instance_;
    }
    void* pName3 = AttributeAssignment_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName3, static_cast<Owned_140718EE0*>(pInstance3));
    void* pInstance4 = Message_141E0FA38::default_instance_;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance4 = Message_141E0FA38::default_instance_;
    }
    void* pName4 = CreateMemberOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName4, static_cast<Owned_140718EE0*>(pInstance4));
    void* pInstance5 = Message_141E0F9B0::default_instance_;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance5 = Message_141E0F9B0::default_instance_;
    }
    void* pName5 = Member_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName5, static_cast<Owned_140718EE0*>(pInstance5));
    void* pInstance6 = Settings_1411A1450::default_instance_;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance6 = Settings_1411A1450::default_instance_;
    }
    void* pName6 = CreateChannelOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName6, static_cast<Owned_140718EE0*>(pInstance6));
    void* pInstance7 = Message_1411A14C0::default_instance_;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance7 = Message_1411A14C0::default_instance_;
    }
    void* pName7 = PublicChannelType_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName7, static_cast<Owned_140718EE0*>(pInstance7));
    void* pInstance8 = Message_1411A2150::default_instance_;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance8 = Message_1411A2150::default_instance_;
    }
    void* pName8 = GetPublicChannelTypesOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName8, static_cast<Owned_140718EE0*>(pInstance8));
    void* pInstance9 = Message_141E0FA08::default_instance_;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance9 = Message_141E0FA08::default_instance_;
    }
    void* pName9 = FindChannelOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName9, static_cast<Owned_140718EE0*>(pInstance9));
    void* pInstance10 = SendMessageOptions_default_instance_;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance10 = SendMessageOptions_default_instance_;
    }
    void* pName10 = SendMessageOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName10, static_cast<Owned_140718EE0*>(pInstance10));
    void* pInstance11 = Message_141E0F9D0::default_instance_;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance11 = Message_141E0F9D0::default_instance_;
    }
    void* pName11 = ChannelMessage_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName11, static_cast<Owned_140718EE0*>(pInstance11));
    void* pInstance12 = PublicChannelState_default_instance_;
    if (!pInstance12)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance12 = PublicChannelState_default_instance_;
    }
    void* pName12 = PublicChannelState_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName12, static_cast<Owned_140718EE0*>(pInstance12));
    void* pInstance13 = Object_1411A67E0::default_instance_;
    if (!pInstance13)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance13 = Object_1411A67E0::default_instance_;
    }
    void* pName13 = Channel_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName13, static_cast<Owned_140718EE0*>(pInstance13));
    void* pInstance14 = D2Object140C60C80Strc::default_instance_;
    if (!pInstance14)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance14 = D2Object140C60C80Strc::default_instance_;
    }
    void* pName14 = ChannelDescription_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName14, static_cast<Owned_140718EE0*>(pInstance14));
    void* pInstance15 = g_0000000141E0F9F8;
    if (!pInstance15)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance15 = g_0000000141E0F9F8;
    }
    void* pName15 = ChannelMembershipState_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName15, static_cast<Owned_140718EE0*>(pInstance15));
    void* pInstance16 = g_0000000141E0F9F0;
    if (!pInstance16)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance16 = g_0000000141E0F9F0;
    }
    void* pName16 = ChannelSlot_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName16, static_cast<Owned_140718EE0*>(pInstance16));
    void* pInstance17 = Message_1411A8B20::default_instance_;
    if (!pInstance17)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance17 = Message_1411A8B20::default_instance_;
    }
    void* pName17 = SendInvitationOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName17, static_cast<Owned_140718EE0*>(pInstance17));
    void* pInstance18 = Message_141E0F9A0::default_instance_;
    if (!pInstance18)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance18 = Message_141E0F9A0::default_instance_;
    }
    void* pName18 = MemberDescription_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName18, static_cast<Owned_140718EE0*>(pInstance18));
    void* pInstance19 = D2Object140C60CA0Strc::default_instance_;
    if (!pInstance19)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance19 = D2Object140C60CA0Strc::default_instance_;
    }
    void* pName19 = ChannelInvitation_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName19, static_cast<Owned_140718EE0*>(pInstance19));
    void* pInstance20 = Message1411AB810::default_instance_;
    if (!pInstance20)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance20 = Message1411AB810::default_instance_;
    }
    void* pName20 = SendSuggestionOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName20, static_cast<Owned_140718EE0*>(pInstance20));
    void* pInstance21 = Message1411AC380::default_instance_;
    if (!pInstance21)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_types_2eproto();
        pInstance21 = Message1411AC380::default_instance_;
    }
    void* pName21 = Suggestion_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName21, static_cast<Owned_140718EE0*>(pInstance21));
}
