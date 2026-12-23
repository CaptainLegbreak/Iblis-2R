// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E10380;   // 0x0000000141E10380
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10388;   // 0x0000000141E10388
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10390;   // 0x0000000141E10390
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* LogonCompleteNotification_descriptor_;   // 0x0000000141F67AB8
extern void* LogonQueueUpdateNotification_descriptor_;   // 0x0000000141F67AE8
extern void* ExternalChallengeNotification_descriptor_;   // 0x0000000141F67AC0

void sub_000000014128B130(void* p1, void* p2);   // 0x000000014128B130
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_listener_2eproto();   // 0x000000014128B310
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014128B1C0
void* sub_000000014128B1C0(void* p1, void* p2)
{
    sub_000000014128B130(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E10380;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_listener_2eproto();
        pFirst = g_0000000141E10380;
    }
    void* pFirstName = LogonCompleteNotification_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E10388;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_listener_2eproto();
        pSecond = g_0000000141E10388;
    }
    void* pSecondName = LogonQueueUpdateNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000140714120* pThird = g_0000000141E10390;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_listener_2eproto();
        pThird = g_0000000141E10390;
    }
    void* pThirdName = ExternalChallengeNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}
