// 0x00000001412B2EF0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001412B2F70
{
    virtual ~Deletable_00000001412B2F70();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_00000001412B2F70* g_0000000141E104E8;   // 0x0000000141E104E8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412B2F70* RoleState_default_instance_;   // 0x0000000141E104F0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Role_descriptor_;   // 0x0000000141F67DC8
extern void* RoleState_descriptor_;   // 0x0000000141F67DE0

void sub_00000001412B2E60(void* p1, void* p2);   // 0x00000001412B2E60
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frole_types_2eproto();   // 0x00000001412B2FE0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412B2EF0
void* sub_00000001412B2EF0(void* p1, void* p2)
{
    sub_00000001412B2E60(p1, p2);
    Deletable_00000001412B2F70* pFirst = g_0000000141E104E8;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frole_types_2eproto();
        pFirst = g_0000000141E104E8;
    }
    void* pFirstName = Role_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_00000001412B2F70* pSecond = RoleState_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frole_types_2eproto();
        pSecond = RoleState_default_instance_;
    }
    void* pSecondName = RoleState_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
