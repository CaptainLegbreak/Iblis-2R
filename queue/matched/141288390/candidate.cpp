// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E10370;   // 0x0000000141E10370
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10368;   // 0x0000000141E10368
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10378;   // 0x0000000141E10378
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* LogonOptions_descriptor_;   // 0x0000000141F67AA8
extern void* LogonRecord_descriptor_;   // 0x0000000141F67A80
extern void* LogonQueueState_descriptor_;   // 0x0000000141F67AB0

void sub_0000000141288300(void* p1, void* p2);   // 0x0000000141288300
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_types_2eproto();   // 0x0000000141288510
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141288390
void* sub_0000000141288390(void* p1, void* p2)
{
    sub_0000000141288300(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E10370;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_types_2eproto();
        pFirst = g_0000000141E10370;
    }
    void* pFirstName = LogonOptions_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E10368;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_types_2eproto();
        pSecond = g_0000000141E10368;
    }
    void* pSecondName = LogonRecord_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000140714120* pThird = g_0000000141E10378;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_types_2eproto();
        pThird = g_0000000141E10378;
    }
    void* pThirdName = LogonQueueState_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}
