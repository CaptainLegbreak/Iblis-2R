// Registers five generated messages' default instances by name, building them on first use.

struct Deletable_00000001411A4850
{
    virtual ~Deletable_00000001411A4850();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001411A4850* g_0000000141D20DB0;   // 0x0000000141D20DB0
extern Deletable_00000001411A4850* g_0000000141D20D90;   // 0x0000000141D20D90
extern Deletable_00000001411A4850* g_0000000141D20DA8;   // 0x0000000141D20DA8
extern Deletable_00000001411A4850* g_0000000141D20DA0;   // 0x0000000141D20DA0
extern Deletable_00000001411A4850* g_0000000141D20D98;   // 0x0000000141D20D98
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BlockedPlayer_descriptor_;   // 0x0000000141E78000
extern const ::google::protobuf::Descriptor* BlockPlayerOptions_descriptor_;   // 0x0000000141E78008
extern const ::google::protobuf::Descriptor* UnblockPlayerOptions_descriptor_;   // 0x0000000141E78018
extern const ::google::protobuf::Descriptor* UnblockPlayerAssignment_descriptor_;   // 0x0000000141E78030
extern const ::google::protobuf::Descriptor* BlockListState_descriptor_;   // 0x0000000141E78040

void sub_00000001411A46A0(void* p1, void* p2);   // 0x00000001411A46A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();   // 0x00000001411A4940
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411A4730
void* sub_00000001411A4730(void* pArg1, void* pArg2)
{
    sub_00000001411A46A0(pArg1, pArg2);
    Deletable_00000001411A4850* p1 = g_0000000141D20DB0;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p1 = g_0000000141D20DB0; }
    void* pN1 = (void*)BlockedPlayer_descriptor_;
    void* pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN1, reinterpret_cast<Owned_1406A91E0*>(p1));
    Deletable_00000001411A4850* p2 = g_0000000141D20D90;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p2 = g_0000000141D20D90; }
    void* pN2 = (void*)BlockPlayerOptions_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN2, reinterpret_cast<Owned_1406A91E0*>(p2));
    Deletable_00000001411A4850* p3 = g_0000000141D20DA8;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p3 = g_0000000141D20DA8; }
    void* pN3 = (void*)UnblockPlayerOptions_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN3, reinterpret_cast<Owned_1406A91E0*>(p3));
    Deletable_00000001411A4850* p4 = g_0000000141D20DA0;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p4 = g_0000000141D20DA0; }
    void* pN4 = (void*)UnblockPlayerAssignment_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN4, reinterpret_cast<Owned_1406A91E0*>(p4));
    Deletable_00000001411A4850* p5 = g_0000000141D20D98;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p5 = g_0000000141D20D98; }
    void* pN5 = (void*)BlockListState_descriptor_;
    pReg = sub_00000001409F0070();
    return sub_00000001409F03A0(pReg, pN5, reinterpret_cast<Owned_1406A91E0*>(p5));
}
