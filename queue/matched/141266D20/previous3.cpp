// 0x0000000141266D20  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E10228;   // 0x0000000141E10228
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10220;   // 0x0000000141E10220
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* RPCMethodConfig_descriptor_;   // 0x0000000141F677A0
extern void* RPCMeterConfig_descriptor_;   // 0x0000000141F677B8

void sub_0000000141266C90(void* p1, void* p2);   // 0x0000000141266C90
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_config_2eproto();   // 0x0000000141266E10
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141266D20
void* sub_0000000141266D20(void* p1, void* p2)
{
    sub_0000000141266C90(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E10228;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_config_2eproto();
        pFirst = g_0000000141E10228;
    }
    void* pFirstName = RPCMethodConfig_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E10220;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_config_2eproto();
        pSecond = g_0000000141E10220;
    }
    void* pSecondName = RPCMeterConfig_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
