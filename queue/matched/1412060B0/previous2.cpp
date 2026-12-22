// 0x00000001412060B0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E0FE48;   // 0x0000000141E0FE48
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FE50;   // 0x0000000141E0FE50
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141F66F68;   // 0x0000000141F66F68
extern void* g_0000000141F66F50;   // 0x0000000141F66F50

void sub_0000000141206020(void* p1, void* p2);   // 0x0000000141206020
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_types_2eproto();   // 0x00000001412061A0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412060B0
void* sub_00000001412060B0(void* p1, void* p2)
{
    sub_0000000141206020(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E0FE48;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_types_2eproto();
        pFirst = g_0000000141E0FE48;
    }
    void* pFirstName = g_0000000141F66F68;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E0FE50;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_types_2eproto();
        pSecond = g_0000000141E0FE50;
    }
    void* pSecondName = g_0000000141F66F50;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
