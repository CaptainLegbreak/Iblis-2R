// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_000000014119F120
{
    virtual ~Deletable_000000014119F120();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_000000014119F120* g_0000000141D20D70;   // 0x0000000141D20D70
extern Deletable_000000014119F120* g_0000000141D20D68;   // 0x0000000141D20D68
extern Deletable_000000014119F120* g_0000000141D20D78;   // 0x0000000141D20D78
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ContentHandleRequest_descriptor_;   // 0x0000000141E77FB0
extern const ::google::protobuf::Descriptor* GetTitleIconsRequest_descriptor_;   // 0x0000000141E77FA0
extern const ::google::protobuf::Descriptor* GetTitleIconsResponse_descriptor_;   // 0x0000000141E77F90

void sub_000000014119EFE0(void* p1, void* p2);   // 0x000000014119EFE0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto();   // 0x000000014119F1C0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014119F070
void* sub_000000014119F070(void* p1, void* p2)
{
    sub_000000014119EFE0(p1, p2);
    Deletable_000000014119F120* pFirst = g_0000000141D20D70;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto();
        pFirst = g_0000000141D20D70;
    }
    void* pFirstName = (void*)ContentHandleRequest_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_000000014119F120* pSecond = g_0000000141D20D68;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto();
        pSecond = g_0000000141D20D68;
    }
    void* pSecondName = (void*)GetTitleIconsRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_000000014119F120* pThird = g_0000000141D20D78;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto();
        pThird = g_0000000141D20D78;
    }
    void* pThirdName = (void*)GetTitleIconsResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}
