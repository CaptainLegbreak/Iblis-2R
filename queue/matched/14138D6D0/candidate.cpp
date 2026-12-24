// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_14138D780
{
    virtual ~Deletable_14138D780();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_14138D780* g_0000000141D217E0;   // 0x0000000141D217E0
extern Deletable_14138D780* g_0000000141D217E8;   // 0x0000000141D217E8
extern Deletable_14138D780* g_0000000141D217D8;   // 0x0000000141D217D8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LimitedTimeEventStatus_descriptor_;   // 0x0000000141E791C8
extern const ::google::protobuf::Descriptor* LimitedTimeEventModifier_descriptor_;   // 0x0000000141E79190
extern const ::google::protobuf::Descriptor* LimitedTimeEventIntegerParam_descriptor_;   // 0x0000000141E791C0

void sub_000000014138D640(void* p1, void* p2);   // 0x000000014138D640
void protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto();   // 0x000000014138D850
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014138D6D0
void* sub_000000014138D6D0(void* p1, void* p2)
{
    sub_000000014138D640(p1, p2);
    Deletable_14138D780* pFirst = g_0000000141D217E0;
    if (!pFirst)
    {
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto();
        pFirst = g_0000000141D217E0;
    }
    void* pFirstName = (void*)LimitedTimeEventStatus_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_14138D780* pSecond = g_0000000141D217E8;
    if (!pSecond)
    {
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto();
        pSecond = g_0000000141D217E8;
    }
    void* pSecondName = (void*)LimitedTimeEventModifier_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_14138D780* pThird = g_0000000141D217D8;
    if (!pThird)
    {
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto();
        pThird = g_0000000141D217D8;
    }
    void* pThirdName = (void*)LimitedTimeEventIntegerParam_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}
