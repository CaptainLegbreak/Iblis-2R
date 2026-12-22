// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E109F0;   // 0x0000000141E109F0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E109E8;   // 0x0000000141E109E8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E109F8;   // 0x0000000141E109F8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* LimitedTimeEventStatus_descriptor_;   // 0x0000000141F68438
extern void* LimitedTimeEventModifier_descriptor_;   // 0x0000000141F68400
extern void* LimitedTimeEventIntegerParam_descriptor_;   // 0x0000000141F68430

void sub_000000014141C460(void* p1, void* p2);   // 0x000000014141C460
void protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto();   // 0x000000014141C670
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014141C4F0
void* sub_000000014141C4F0(void* p1, void* p2)
{
    sub_000000014141C460(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E109F0;
    if (!pFirst)
    {
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto();
        pFirst = g_0000000141E109F0;
    }
    void* pFirstName = LimitedTimeEventStatus_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E109E8;
    if (!pSecond)
    {
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto();
        pSecond = g_0000000141E109E8;
    }
    void* pSecondName = LimitedTimeEventModifier_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000140714120* pThird = g_0000000141E109F8;
    if (!pThird)
    {
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto();
        pThird = g_0000000141E109F8;
    }
    void* pThirdName = LimitedTimeEventIntegerParam_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}
