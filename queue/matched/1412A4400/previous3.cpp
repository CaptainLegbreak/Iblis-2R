// 0x00000001412A4400  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E10488;   // 0x0000000141E10488
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10480;   // 0x0000000141E10480
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Invitation_descriptor_;   // 0x0000000141F67CD0
extern void* InvitationParams_descriptor_;   // 0x0000000141F67CD8

void sub_00000001412A4370(void* p1, void* p2);   // 0x00000001412A4370
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x00000001412A44F0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412A4400
void* sub_00000001412A4400(void* p1, void* p2)
{
    sub_00000001412A4370(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E10488;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
        pFirst = g_0000000141E10488;
    }
    void* pFirstName = Invitation_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E10480;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
        pSecond = g_0000000141E10480;
    }
    void* pSecondName = InvitationParams_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
