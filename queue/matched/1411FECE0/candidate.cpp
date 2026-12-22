// Registers six generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E0FE10;   // 0x0000000141E0FE10
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FE08;   // 0x0000000141E0FE08
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FE20;   // 0x0000000141E0FE20
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FE18;   // 0x0000000141E0FE18
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FE00;   // 0x0000000141E0FE00
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FE28;   // 0x0000000141E0FE28
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* WhisperNotification_descriptor_;   // 0x0000000141F66EC0
extern void* WhisperEchoNotification_descriptor_;   // 0x0000000141F66F08
extern void* TypingIndicatorNotification_descriptor_;   // 0x0000000141F66EB8
extern void* AdvanceViewTimeNotification_descriptor_;   // 0x0000000141F66EB0
extern void* WhisperUpdatedNotification_descriptor_;   // 0x0000000141F66F00
extern void* AdvanceClearTimeNotification_descriptor_;   // 0x0000000141F66EF0

void sub_00000001411FEC50(void* p1, void* p2);   // 0x00000001411FEC50
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto();   // 0x00000001411FEF50
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411FECE0
void* sub_00000001411FECE0(void* pArg1, void* pArg2)
{
    sub_00000001411FEC50(pArg1, pArg2);
    Deletable_0000000140714120* p1 = g_0000000141E0FE10;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p1 = g_0000000141E0FE10; }
    void* pN1 = WhisperNotification_descriptor_;
    void* pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN1, reinterpret_cast<Owned_140718EE0*>(p1));
    Deletable_0000000140714120* p2 = g_0000000141E0FE08;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p2 = g_0000000141E0FE08; }
    void* pN2 = WhisperEchoNotification_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN2, reinterpret_cast<Owned_140718EE0*>(p2));
    Deletable_0000000140714120* p3 = g_0000000141E0FE20;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p3 = g_0000000141E0FE20; }
    void* pN3 = TypingIndicatorNotification_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN3, reinterpret_cast<Owned_140718EE0*>(p3));
    Deletable_0000000140714120* p4 = g_0000000141E0FE18;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p4 = g_0000000141E0FE18; }
    void* pN4 = AdvanceViewTimeNotification_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN4, reinterpret_cast<Owned_140718EE0*>(p4));
    Deletable_0000000140714120* p5 = g_0000000141E0FE00;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p5 = g_0000000141E0FE00; }
    void* pN5 = WhisperUpdatedNotification_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN5, reinterpret_cast<Owned_140718EE0*>(p5));
    Deletable_0000000140714120* p6 = g_0000000141E0FE28;
    if (!p6) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto(); p6 = g_0000000141E0FE28; }
    void* pN6 = AdvanceClearTimeNotification_descriptor_;
    pReg = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pReg, pN6, reinterpret_cast<Owned_140718EE0*>(p6));
}
