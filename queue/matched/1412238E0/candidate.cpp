// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E0FFA0;   // 0x0000000141E0FFA0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FF98;   // 0x0000000141E0FF98
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FF90;   // 0x0000000141E0FF90
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* ContentHandleRequest_descriptor_;   // 0x0000000141F67220
extern void* GetTitleIconsRequest_descriptor_;   // 0x0000000141F67210
extern void* GetTitleIconsResponse_descriptor_;   // 0x0000000141F67200

void sub_0000000141223850(void* p1, void* p2);   // 0x0000000141223850
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto();   // 0x0000000141223A30
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412238E0
void* sub_00000001412238E0(void* p1, void* p2)
{
    sub_0000000141223850(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E0FFA0;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto();
        pFirst = g_0000000141E0FFA0;
    }
    void* pFirstName = ContentHandleRequest_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E0FF98;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto();
        pSecond = g_0000000141E0FF98;
    }
    void* pSecondName = GetTitleIconsRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000140714120* pThird = g_0000000141E0FF90;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto();
        pThird = g_0000000141E0FF90;
    }
    void* pThirdName = GetTitleIconsResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}
