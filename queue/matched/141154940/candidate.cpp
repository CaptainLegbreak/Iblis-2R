// Registers six generated messages' default instances by name, building them on first use.

struct Deletable_0000000141154A90
{
    virtual ~Deletable_0000000141154A90();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000141154A90* g_0000000141D20A50;   // 0x0000000141D20A50
extern Deletable_0000000141154A90* g_0000000141D20A30;   // 0x0000000141D20A30
extern Deletable_0000000141154A90* g_0000000141D20A58;   // 0x0000000141D20A58
extern Deletable_0000000141154A90* g_0000000141D20A48;   // 0x0000000141D20A48
extern Deletable_0000000141154A90* g_0000000141D20A40;   // 0x0000000141D20A40
extern Deletable_0000000141154A90* g_0000000141D20A38;   // 0x0000000141D20A38
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* AddRecentPlayersOptions_descriptor_;   // 0x0000000141E77928
extern const ::google::protobuf::Descriptor* RecentPlayerOptions_descriptor_;   // 0x0000000141E778D8
extern const ::google::protobuf::Descriptor* ClearRecentPlayersOptions_descriptor_;   // 0x0000000141E778E8
extern const ::google::protobuf::Descriptor* RecentPlayerRemovedAssignment_descriptor_;   // 0x0000000141E778F0
extern const ::google::protobuf::Descriptor* RecentPlayer_descriptor_;   // 0x0000000141E77918
extern const ::google::protobuf::Descriptor* RecentPlayersState_descriptor_;   // 0x0000000141E77910

void sub_00000001411548B0(void* p1, void* p2);   // 0x00000001411548B0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();   // 0x0000000141154BB0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141154940
void* sub_0000000141154940(void* pArg1, void* pArg2)
{
    sub_00000001411548B0(pArg1, pArg2);
    Deletable_0000000141154A90* p1 = g_0000000141D20A50;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p1 = g_0000000141D20A50; }
    void* pN1 = (void*)AddRecentPlayersOptions_descriptor_;
    void* pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN1, reinterpret_cast<Owned_1406A91E0*>(p1));
    Deletable_0000000141154A90* p2 = g_0000000141D20A30;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p2 = g_0000000141D20A30; }
    void* pN2 = (void*)RecentPlayerOptions_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN2, reinterpret_cast<Owned_1406A91E0*>(p2));
    Deletable_0000000141154A90* p3 = g_0000000141D20A58;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p3 = g_0000000141D20A58; }
    void* pN3 = (void*)ClearRecentPlayersOptions_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN3, reinterpret_cast<Owned_1406A91E0*>(p3));
    Deletable_0000000141154A90* p4 = g_0000000141D20A48;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p4 = g_0000000141D20A48; }
    void* pN4 = (void*)RecentPlayerRemovedAssignment_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN4, reinterpret_cast<Owned_1406A91E0*>(p4));
    Deletable_0000000141154A90* p5 = g_0000000141D20A40;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p5 = g_0000000141D20A40; }
    void* pN5 = (void*)RecentPlayer_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN5, reinterpret_cast<Owned_1406A91E0*>(p5));
    Deletable_0000000141154A90* p6 = g_0000000141D20A38;
    if (!p6) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p6 = g_0000000141D20A38; }
    void* pN6 = (void*)RecentPlayersState_descriptor_;
    pReg = sub_00000001409F0070();
    return sub_00000001409F03A0(pReg, pN6, reinterpret_cast<Owned_1406A91E0*>(p6));
}
