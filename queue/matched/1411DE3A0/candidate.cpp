// Registers five generated messages' default instances by name, building them on first use.

struct Deletable_00000001411DE4C0
{
    virtual ~Deletable_00000001411DE4C0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001411DE4C0* ChannelStateChangedNotification_default_instance_;   // 0x0000000141D20FF0
extern Deletable_00000001411DE4C0* MemberAddedNotification_default_instance_;   // 0x0000000141D20FD8
extern Deletable_00000001411DE4C0* MemberRemovedNotification_default_instance_;   // 0x0000000141D20FD0
extern Deletable_00000001411DE4C0* MemberStateChangedNotification_default_instance_;   // 0x0000000141D20FE0
extern Deletable_00000001411DE4C0* MemberRoleChangedNotification_default_instance_;   // 0x0000000141D20FE8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ChannelStateChangedNotification_descriptor_;   // 0x0000000141E78520
extern const ::google::protobuf::Descriptor* MemberAddedNotification_descriptor_;   // 0x0000000141E78510
extern const ::google::protobuf::Descriptor* MemberRemovedNotification_descriptor_;   // 0x0000000141E78518
extern const ::google::protobuf::Descriptor* MemberStateChangedNotification_descriptor_;   // 0x0000000141E78528
extern const ::google::protobuf::Descriptor* MemberRoleChangedNotification_descriptor_;   // 0x0000000141E784E8

void sub_00000001411DE310(void* p1, void* p2);   // 0x00000001411DE310
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto();   // 0x00000001411DE5B0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411DE3A0
void* sub_00000001411DE3A0(void* pArg1, void* pArg2)
{
    sub_00000001411DE310(pArg1, pArg2);
    Deletable_00000001411DE4C0* p1 = ChannelStateChangedNotification_default_instance_;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p1 = ChannelStateChangedNotification_default_instance_; }
    void* pN1 = (void*)ChannelStateChangedNotification_descriptor_;
    void* pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN1, reinterpret_cast<Owned_1406A91E0*>(p1));
    Deletable_00000001411DE4C0* p2 = MemberAddedNotification_default_instance_;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p2 = MemberAddedNotification_default_instance_; }
    void* pN2 = (void*)MemberAddedNotification_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN2, reinterpret_cast<Owned_1406A91E0*>(p2));
    Deletable_00000001411DE4C0* p3 = MemberRemovedNotification_default_instance_;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p3 = MemberRemovedNotification_default_instance_; }
    void* pN3 = (void*)MemberRemovedNotification_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN3, reinterpret_cast<Owned_1406A91E0*>(p3));
    Deletable_00000001411DE4C0* p4 = MemberStateChangedNotification_default_instance_;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p4 = MemberStateChangedNotification_default_instance_; }
    void* pN4 = (void*)MemberStateChangedNotification_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN4, reinterpret_cast<Owned_1406A91E0*>(p4));
    Deletable_00000001411DE4C0* p5 = MemberRoleChangedNotification_default_instance_;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_listener_2eproto(); p5 = MemberRoleChangedNotification_default_instance_; }
    void* pN5 = (void*)MemberRoleChangedNotification_descriptor_;
    pReg = sub_00000001409F0070();
    return sub_00000001409F03A0(pReg, pN5, reinterpret_cast<Owned_1406A91E0*>(p5));
}
