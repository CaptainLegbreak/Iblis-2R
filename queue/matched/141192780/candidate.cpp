// Registers six generated messages' default instances by name, building them on first use.

struct Message_141196B40
{
    virtual ~Message_141196B40();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern void* g_0000000141E0F958;   // 0x0000000141E0F958
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E0F960;   // 0x0000000141E0F960
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Field_default_instance_;   // 0x0000000141E0F978
// iblis: differs the same default instance; the other unit names it by its own message type
extern Message_141196B40* FieldOperation_default_instance_;   // 0x0000000141E0F948
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E0F950;   // 0x0000000141E0F950
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* ChannelState_default_instance_;   // 0x0000000141E0F970
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* RichPresenceLocalizationKey_descriptor_;   // 0x0000000141F664E0
extern void* FieldKey_descriptor_;   // 0x0000000141F664E8
extern void* Field_descriptor_;   // 0x0000000141F664D8
extern void* FieldOperation_descriptor_;   // 0x0000000141F664C8
extern void* PresenceState_descriptor_;   // 0x0000000141F664D0
extern void* ChannelState_descriptor_;   // 0x0000000141F664F8

void sub_00000001411926F0(void* p1, void* p2);   // 0x00000001411926F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();   // 0x0000000141192A20
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141192780
void* sub_0000000141192780(void* pArg1, void* pArg2)
{
    sub_00000001411926F0(pArg1, pArg2);
    Message_141196B40* p1 = (Message_141196B40*)g_0000000141E0F958;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p1 = (Message_141196B40*)g_0000000141E0F958; }
    void* pN1 = RichPresenceLocalizationKey_descriptor_;
    void* pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN1, reinterpret_cast<Owned_140718EE0*>(p1));
    Message_141196B40* p2 = (Message_141196B40*)g_0000000141E0F960;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p2 = (Message_141196B40*)g_0000000141E0F960; }
    void* pN2 = FieldKey_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN2, reinterpret_cast<Owned_140718EE0*>(p2));
    Message_141196B40* p3 = (Message_141196B40*)Field_default_instance_;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p3 = (Message_141196B40*)Field_default_instance_; }
    void* pN3 = Field_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN3, reinterpret_cast<Owned_140718EE0*>(p3));
    Message_141196B40* p4 = FieldOperation_default_instance_;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p4 = FieldOperation_default_instance_; }
    void* pN4 = FieldOperation_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN4, reinterpret_cast<Owned_140718EE0*>(p4));
    Message_141196B40* p5 = (Message_141196B40*)g_0000000141E0F950;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p5 = (Message_141196B40*)g_0000000141E0F950; }
    void* pN5 = PresenceState_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN5, reinterpret_cast<Owned_140718EE0*>(p5));
    Message_141196B40* p6 = (Message_141196B40*)ChannelState_default_instance_;
    if (!p6) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p6 = (Message_141196B40*)ChannelState_default_instance_; }
    void* pN6 = ChannelState_descriptor_;
    pReg = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pReg, pN6, reinterpret_cast<Owned_140718EE0*>(p6));
}
