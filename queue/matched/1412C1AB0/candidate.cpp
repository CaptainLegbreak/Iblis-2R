// 0x00000001412C1AB0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001412C1B30
{
    virtual ~Deletable_00000001412C1B30();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_00000001412C1B30* g_0000000141E10578;   // 0x0000000141E10578
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412C1B30* g_0000000141E10570;   // 0x0000000141E10570
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* ChallengeExternalRequest_descriptor_;   // 0x0000000141F67EE8
extern void* ChallengeExternalResult_descriptor_;   // 0x0000000141F67EF8

void sub_00000001412C1A20(void* p1, void* p2);   // 0x00000001412C1A20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchallenge_service_2eproto();   // 0x00000001412C1BA0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412C1AB0
void* sub_00000001412C1AB0(void* p1, void* p2)
{
    sub_00000001412C1A20(p1, p2);
    Deletable_00000001412C1B30* pFirst = g_0000000141E10578;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchallenge_service_2eproto();
        pFirst = g_0000000141E10578;
    }
    void* pFirstName = ChallengeExternalRequest_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_00000001412C1B30* pSecond = g_0000000141E10570;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchallenge_service_2eproto();
        pSecond = g_0000000141E10570;
    }
    void* pSecondName = ChallengeExternalResult_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
