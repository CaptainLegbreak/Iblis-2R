// Registers six generated messages' default instances by name, building them on first use.

struct Deletable_000000014117A5F0
{
    virtual ~Deletable_000000014117A5F0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_000000014117A5F0* WhisperNotification_default_instance_;   // 0x0000000141D20C00
extern Deletable_000000014117A5F0* WhisperEchoNotification_default_instance_;   // 0x0000000141D20BF0
extern Deletable_000000014117A5F0* TypingIndicatorNotification_default_instance_;   // 0x0000000141D20BD8
extern Deletable_000000014117A5F0* AdvanceViewTimeNotification_default_instance_;   // 0x0000000141D20BE0
extern Deletable_000000014117A5F0* WhisperUpdatedNotification_default_instance_;   // 0x0000000141D20BF8
extern Deletable_000000014117A5F0* AdvanceClearTimeNotification_default_instance_;   // 0x0000000141D20BE8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* WhisperNotification_descriptor_;   // 0x0000000141E77C50
extern const ::google::protobuf::Descriptor* WhisperEchoNotification_descriptor_;   // 0x0000000141E77C98
extern const ::google::protobuf::Descriptor* TypingIndicatorNotification_descriptor_;   // 0x0000000141E77C48
extern const ::google::protobuf::Descriptor* AdvanceViewTimeNotification_descriptor_;   // 0x0000000141E77C40
extern const ::google::protobuf::Descriptor* WhisperUpdatedNotification_descriptor_;   // 0x0000000141E77C90
extern const ::google::protobuf::Descriptor* AdvanceClearTimeNotification_descriptor_;   // 0x0000000141E77C80

void sub_000000014117A410(void* p1, void* p2);   // 0x000000014117A410
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto();   // 0x000000014117A710
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014117A4A0
void* sub_000000014117A4A0(void* pArg1, void* pArg2)
{
    sub_000000014117A410(pArg1, pArg2);
    Deletable_000000014117A5F0* p1 = WhisperNotification_default_instance_;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p1 = WhisperNotification_default_instance_; }
    void* pN1 = (void*)WhisperNotification_descriptor_;
    void* pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN1, reinterpret_cast<Owned_1406A91E0*>(p1));
    Deletable_000000014117A5F0* p2 = WhisperEchoNotification_default_instance_;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p2 = WhisperEchoNotification_default_instance_; }
    void* pN2 = (void*)WhisperEchoNotification_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN2, reinterpret_cast<Owned_1406A91E0*>(p2));
    Deletable_000000014117A5F0* p3 = TypingIndicatorNotification_default_instance_;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p3 = TypingIndicatorNotification_default_instance_; }
    void* pN3 = (void*)TypingIndicatorNotification_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN3, reinterpret_cast<Owned_1406A91E0*>(p3));
    Deletable_000000014117A5F0* p4 = AdvanceViewTimeNotification_default_instance_;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p4 = AdvanceViewTimeNotification_default_instance_; }
    void* pN4 = (void*)AdvanceViewTimeNotification_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN4, reinterpret_cast<Owned_1406A91E0*>(p4));
    Deletable_000000014117A5F0* p5 = WhisperUpdatedNotification_default_instance_;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p5 = WhisperUpdatedNotification_default_instance_; }
    void* pN5 = (void*)WhisperUpdatedNotification_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN5, reinterpret_cast<Owned_1406A91E0*>(p5));
    Deletable_000000014117A5F0* p6 = AdvanceClearTimeNotification_default_instance_;
    if (!p6) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p6 = AdvanceClearTimeNotification_default_instance_; }
    void* pN6 = (void*)AdvanceClearTimeNotification_descriptor_;
    pReg = sub_00000001409F0070();
    return sub_00000001409F03A0(pReg, pN6, reinterpret_cast<Owned_1406A91E0*>(p6));
}
