// 0x00000001412ADFF0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E104C8;   // 0x0000000141E104C8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E104D0;   // 0x0000000141E104D0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* SubscribeNotification_descriptor_;   // 0x0000000141F67D88
extern void* StateChangedNotification_descriptor_;   // 0x0000000141F67D90

void sub_00000001412ADF60(void* p1, void* p2);   // 0x00000001412ADF60
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_listener_2eproto();   // 0x00000001412AE0E0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412ADFF0
void* sub_00000001412ADFF0(void* p1, void* p2)
{
    sub_00000001412ADF60(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E104C8;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_listener_2eproto();
        pFirst = g_0000000141E104C8;
    }
    void* pFirstName = SubscribeNotification_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E104D0;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_listener_2eproto();
        pSecond = g_0000000141E104D0;
    }
    void* pSecondName = StateChangedNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
