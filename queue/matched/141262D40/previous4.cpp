// Registers five generated messages' default instances by name, building them on first use.

struct Deletable_0000000141262E60
{
    virtual ~Deletable_0000000141262E60();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000141262E60* ChannelStateChangedNotification_default_instance_;   // 0x0000000141E10208
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141262E60* MemberAddedNotification_default_instance_;   // 0x0000000141E10218
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141262E60* MemberRemovedNotification_default_instance_;   // 0x0000000141E101F8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141262E60* MemberStateChangedNotification_default_instance_;   // 0x0000000141E10210
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141262E60* MemberRoleChangedNotification_default_instance_;   // 0x0000000141E10200
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* ChannelStateChangedNotification_descriptor_;   // 0x0000000141F67790
extern void* MemberAddedNotification_descriptor_;   // 0x0000000141F67780
extern void* MemberRemovedNotification_descriptor_;   // 0x0000000141F67788
extern void* MemberStateChangedNotification_descriptor_;   // 0x0000000141F67798
extern void* MemberRoleChangedNotification_descriptor_;   // 0x0000000141F67758

void sub_0000000141262CB0(void* p1, void* p2);   // 0x0000000141262CB0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto();   // 0x0000000141262F50
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141262D40
void* sub_0000000141262D40(void* pArg1, void* pArg2)
{
    sub_0000000141262CB0(pArg1, pArg2);
    Deletable_0000000141262E60* p1 = ChannelStateChangedNotification_default_instance_;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p1 = ChannelStateChangedNotification_default_instance_; }
    void* pN1 = ChannelStateChangedNotification_descriptor_;
    void* pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN1, reinterpret_cast<Owned_140718EE0*>(p1));
    Deletable_0000000141262E60* p2 = MemberAddedNotification_default_instance_;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p2 = MemberAddedNotification_default_instance_; }
    void* pN2 = MemberAddedNotification_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN2, reinterpret_cast<Owned_140718EE0*>(p2));
    Deletable_0000000141262E60* p3 = MemberRemovedNotification_default_instance_;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p3 = MemberRemovedNotification_default_instance_; }
    void* pN3 = MemberRemovedNotification_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN3, reinterpret_cast<Owned_140718EE0*>(p3));
    Deletable_0000000141262E60* p4 = MemberStateChangedNotification_default_instance_;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p4 = MemberStateChangedNotification_default_instance_; }
    void* pN4 = MemberStateChangedNotification_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN4, reinterpret_cast<Owned_140718EE0*>(p4));
    Deletable_0000000141262E60* p5 = MemberRoleChangedNotification_default_instance_;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p5 = MemberRoleChangedNotification_default_instance_; }
    void* pN5 = MemberRoleChangedNotification_descriptor_;
    pReg = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pReg, pN5, reinterpret_cast<Owned_140718EE0*>(p5));
}
