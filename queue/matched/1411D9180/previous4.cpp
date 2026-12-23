// Registers six generated messages' default instances by name, building them on first use.

struct Deletable_00000001411D92D0
{
    virtual ~Deletable_00000001411D92D0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_00000001411D92D0* g_0000000141E0FC80;   // 0x0000000141E0FC80
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001411D92D0* g_0000000141E0FC60;   // 0x0000000141E0FC60
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001411D92D0* g_0000000141E0FC58;   // 0x0000000141E0FC58
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001411D92D0* g_0000000141E0FC78;   // 0x0000000141E0FC78
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001411D92D0* g_0000000141E0FC68;   // 0x0000000141E0FC68
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001411D92D0* g_0000000141E0FC70;   // 0x0000000141E0FC70
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* AddRecentPlayersOptions_descriptor_;   // 0x0000000141F66B98
extern void* RecentPlayerOptions_descriptor_;   // 0x0000000141F66B48
extern void* ClearRecentPlayersOptions_descriptor_;   // 0x0000000141F66B58
extern void* RecentPlayerRemovedAssignment_descriptor_;   // 0x0000000141F66B60
extern void* RecentPlayer_descriptor_;   // 0x0000000141F66B88
extern void* RecentPlayersState_descriptor_;   // 0x0000000141F66B80

void sub_00000001411D90F0(void* p1, void* p2);   // 0x00000001411D90F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto();   // 0x00000001411D93F0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411D9180
void* sub_00000001411D9180(void* pArg1, void* pArg2)
{
    sub_00000001411D90F0(pArg1, pArg2);
    Deletable_00000001411D92D0* p1 = g_0000000141E0FC80;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p1 = g_0000000141E0FC80; }
    void* pN1 = AddRecentPlayersOptions_descriptor_;
    void* pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN1, reinterpret_cast<Owned_140718EE0*>(p1));
    Deletable_00000001411D92D0* p2 = g_0000000141E0FC60;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p2 = g_0000000141E0FC60; }
    void* pN2 = RecentPlayerOptions_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN2, reinterpret_cast<Owned_140718EE0*>(p2));
    Deletable_00000001411D92D0* p3 = g_0000000141E0FC58;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p3 = g_0000000141E0FC58; }
    void* pN3 = ClearRecentPlayersOptions_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN3, reinterpret_cast<Owned_140718EE0*>(p3));
    Deletable_00000001411D92D0* p4 = g_0000000141E0FC78;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p4 = g_0000000141E0FC78; }
    void* pN4 = RecentPlayerRemovedAssignment_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN4, reinterpret_cast<Owned_140718EE0*>(p4));
    Deletable_00000001411D92D0* p5 = g_0000000141E0FC68;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p5 = g_0000000141E0FC68; }
    void* pN5 = RecentPlayer_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN5, reinterpret_cast<Owned_140718EE0*>(p5));
    Deletable_00000001411D92D0* p6 = g_0000000141E0FC70;
    if (!p6) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_types_2eproto(); p6 = g_0000000141E0FC70; }
    void* pN6 = RecentPlayersState_descriptor_;
    pReg = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pReg, pN6, reinterpret_cast<Owned_140718EE0*>(p6));
}
