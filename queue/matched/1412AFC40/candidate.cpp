// 0x00000001412AFC40  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001412AFCC0
{
    virtual ~Deletable_00000001412AFCC0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_00000001412AFCC0* g_0000000141E104D8;   // 0x0000000141E104D8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412AFCC0* g_0000000141E104E0;   // 0x0000000141E104E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* BlockedPlayerAddedNotification_descriptor_;   // 0x0000000141F67DA8
extern void* BlockedPlayerRemovedNotification_descriptor_;   // 0x0000000141F67DC0

void sub_00000001412AFBB0(void* p1, void* p2);   // 0x00000001412AFBB0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_listener_2eproto();   // 0x00000001412AFD30
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412AFC40
void* sub_00000001412AFC40(void* p1, void* p2)
{
    sub_00000001412AFBB0(p1, p2);
    Deletable_00000001412AFCC0* pFirst = g_0000000141E104D8;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_listener_2eproto();
        pFirst = g_0000000141E104D8;
    }
    void* pFirstName = BlockedPlayerAddedNotification_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_00000001412AFCC0* pSecond = g_0000000141E104E0;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_listener_2eproto();
        pSecond = g_0000000141E104E0;
    }
    void* pSecondName = BlockedPlayerRemovedNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
