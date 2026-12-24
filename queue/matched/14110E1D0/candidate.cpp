// Registers six generated messages' default instances by name, building them on first use.

struct Deletable_00000001406A4420
{
    virtual ~Deletable_00000001406A4420();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406A4420* g_0000000141D20730;   // 0x0000000141D20730
extern Deletable_00000001406A4420* g_0000000141D20738;   // 0x0000000141D20738
extern void* Field_default_instance_;   // 0x0000000141D20720
extern Deletable_00000001406A4420* g_0000000141D20750;   // 0x0000000141D20750
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D20748;   // 0x0000000141D20748
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D20728;   // 0x0000000141D20728
// iblis: differs the same default instance; the other unit names it by its own message type
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* RichPresenceLocalizationKey_descriptor_;   // 0x0000000141E77270
extern const ::google::protobuf::Descriptor* FieldKey_descriptor_;   // 0x0000000141E77278
extern const ::google::protobuf::Descriptor* Field_descriptor_;   // 0x0000000141E77268
extern const ::google::protobuf::Descriptor* FieldOperation_descriptor_;   // 0x0000000141E77258
extern const ::google::protobuf::Descriptor* PresenceState_descriptor_;   // 0x0000000141E77260
extern const ::google::protobuf::Descriptor* ChannelState_descriptor_;   // 0x0000000141E77288

void sub_000000014110E140(void* p1, void* p2);   // 0x000000014110E140
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto();   // 0x000000014110E470
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014110E1D0
void* sub_000000014110E1D0(void* pArg1, void* pArg2)
{
    sub_000000014110E140(pArg1, pArg2);
    Deletable_00000001406A4420* p1 = g_0000000141D20730;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p1 = g_0000000141D20730; }
    void* pN1 = (void*)RichPresenceLocalizationKey_descriptor_;
    void* pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN1, reinterpret_cast<Owned_1406A91E0*>(p1));
    Deletable_00000001406A4420* p2 = g_0000000141D20738;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p2 = g_0000000141D20738; }
    void* pN2 = (void*)FieldKey_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN2, reinterpret_cast<Owned_1406A91E0*>(p2));
    Deletable_00000001406A4420* p3 = (Deletable_00000001406A4420*)Field_default_instance_;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p3 = (Deletable_00000001406A4420*)Field_default_instance_; }
    void* pN3 = (void*)Field_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN3, reinterpret_cast<Owned_1406A91E0*>(p3));
    Deletable_00000001406A4420* p4 = g_0000000141D20750;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p4 = g_0000000141D20750; }
    void* pN4 = (void*)FieldOperation_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN4, reinterpret_cast<Owned_1406A91E0*>(p4));
    Deletable_00000001406A4420* p5 = g_0000000141D20748;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p5 = g_0000000141D20748; }
    void* pN5 = (void*)PresenceState_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN5, reinterpret_cast<Owned_1406A91E0*>(p5));
    Deletable_00000001406A4420* p6 = g_0000000141D20728;
    if (!p6) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_types_2eproto(); p6 = g_0000000141D20728; }
    void* pN6 = (void*)ChannelState_descriptor_;
    pReg = sub_00000001409F0070();
    return sub_00000001409F03A0(pReg, pN6, reinterpret_cast<Owned_1406A91E0*>(p6));
}
