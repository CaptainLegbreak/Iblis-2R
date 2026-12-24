// 0x000000014122B0F0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_000000014122B170
{
    virtual ~Deletable_000000014122B170();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_000000014122B170* g_0000000141D212B0;   // 0x0000000141D212B0
extern Deletable_000000014122B170* g_0000000141D212B8;   // 0x0000000141D212B8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BlockedPlayerAddedNotification_descriptor_;   // 0x0000000141E78B38
extern const ::google::protobuf::Descriptor* BlockedPlayerRemovedNotification_descriptor_;   // 0x0000000141E78B50

void sub_000000014122B060(void* p1, void* p2);   // 0x000000014122B060
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_listener_2eproto();   // 0x000000014122B1E0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014122B0F0
void* sub_000000014122B0F0(void* p1, void* p2)
{
    sub_000000014122B060(p1, p2);
    Deletable_000000014122B170* pFirst = g_0000000141D212B0;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_listener_2eproto();
        pFirst = g_0000000141D212B0;
    }
    void* pFirstName = (void*)BlockedPlayerAddedNotification_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_000000014122B170* pSecond = g_0000000141D212B8;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_listener_2eproto();
        pSecond = g_0000000141D212B8;
    }
    void* pSecondName = (void*)BlockedPlayerRemovedNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
