// 0x000000014123CF60  registers two generated messages' default instances by name, building them on first use.

struct Deletable_000000014123CFE0
{
    virtual ~Deletable_000000014123CFE0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_000000014123CFE0* g_0000000141D21350;   // 0x0000000141D21350
extern Deletable_000000014123CFE0* g_0000000141D21348;   // 0x0000000141D21348
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ChallengeExternalRequest_descriptor_;   // 0x0000000141E78C78
extern const ::google::protobuf::Descriptor* ChallengeExternalResult_descriptor_;   // 0x0000000141E78C88

void sub_000000014123CED0(void* p1, void* p2);   // 0x000000014123CED0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchallenge_service_2eproto();   // 0x000000014123D050
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014123CF60
void* sub_000000014123CF60(void* p1, void* p2)
{
    sub_000000014123CED0(p1, p2);
    Deletable_000000014123CFE0* pFirst = g_0000000141D21350;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchallenge_service_2eproto();
        pFirst = g_0000000141D21350;
    }
    void* pFirstName = (void*)ChallengeExternalRequest_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_000000014123CFE0* pSecond = g_0000000141D21348;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchallenge_service_2eproto();
        pSecond = g_0000000141D21348;
    }
    void* pSecondName = (void*)ChallengeExternalResult_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
