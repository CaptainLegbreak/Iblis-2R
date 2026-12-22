// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

namespace FirstInstance_141250700
{
    extern Deletable_0000000140714120* default_instance_;   // 0x0000000141E10138
}
namespace SecondInstance_141250700
{
    extern Deletable_0000000140714120* default_instance_;   // 0x0000000141E10128
}
extern Deletable_0000000140714120* g_0000000141E10130;   // 0x0000000141E10130
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* SubscribeRequest_descriptor_;   // 0x0000000141F675A8
extern void* UnsubscribeRequest_descriptor_;   // 0x0000000141F67580
extern void* PublishRequest_descriptor_;   // 0x0000000141F67598

void sub_0000000141250670(void* p1, void* p2);   // 0x0000000141250670
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();   // 0x0000000141250850
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141250700
void* sub_0000000141250700(void* p1, void* p2)
{
    sub_0000000141250670(p1, p2);
    Deletable_0000000140714120* pFirst = FirstInstance_141250700::default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();
        pFirst = FirstInstance_141250700::default_instance_;
    }
    void* pFirstName = SubscribeRequest_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = SecondInstance_141250700::default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();
        pSecond = SecondInstance_141250700::default_instance_;
    }
    void* pSecondName = UnsubscribeRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000140714120* pThird = g_0000000141E10130;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();
        pThird = g_0000000141E10130;
    }
    void* pThirdName = PublishRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}
