// 0x00000001412B7F00  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001412B7F80
{
    virtual ~Deletable_00000001412B7F80();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_00000001412B7F80* g_0000000141E10500;   // 0x0000000141E10500
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412B7F80* g_0000000141E10508;   // 0x0000000141E10508
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* RecentPlayersAddedNotification_descriptor_;   // 0x0000000141F67E28
extern void* RecentPlayersRemovedNotification_descriptor_;   // 0x0000000141F67E18

void sub_00000001412B7E70(void* p1, void* p2);   // 0x00000001412B7E70
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_listener_2eproto();   // 0x00000001412B7FF0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412B7F00
void* sub_00000001412B7F00(void* p1, void* p2)
{
    sub_00000001412B7E70(p1, p2);
    Deletable_00000001412B7F80* pFirst = g_0000000141E10500;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_listener_2eproto();
        pFirst = g_0000000141E10500;
    }
    void* pFirstName = RecentPlayersAddedNotification_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_00000001412B7F80* pSecond = g_0000000141E10508;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_listener_2eproto();
        pSecond = g_0000000141E10508;
    }
    void* pSecondName = RecentPlayersRemovedNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
