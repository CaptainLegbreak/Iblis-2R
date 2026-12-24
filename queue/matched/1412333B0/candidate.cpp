// 0x00000001412333B0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000141233430
{
    virtual ~Deletable_0000000141233430();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000141233430* g_0000000141D212E0;   // 0x0000000141D212E0
extern Deletable_0000000141233430* g_0000000141D212D8;   // 0x0000000141D212D8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* RecentPlayersAddedNotification_descriptor_;   // 0x0000000141E78BB8
extern const ::google::protobuf::Descriptor* RecentPlayersRemovedNotification_descriptor_;   // 0x0000000141E78BA8

void sub_0000000141233320(void* p1, void* p2);   // 0x0000000141233320
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_listener_2eproto();   // 0x00000001412334A0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001412333B0
void* sub_00000001412333B0(void* p1, void* p2)
{
    sub_0000000141233320(p1, p2);
    Deletable_0000000141233430* pFirst = g_0000000141D212E0;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_listener_2eproto();
        pFirst = g_0000000141D212E0;
    }
    void* pFirstName = (void*)RecentPlayersAddedNotification_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000141233430* pSecond = g_0000000141D212D8;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_listener_2eproto();
        pSecond = g_0000000141D212D8;
    }
    void* pSecondName = (void*)RecentPlayersRemovedNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
