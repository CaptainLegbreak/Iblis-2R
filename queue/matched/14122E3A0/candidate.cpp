// 0x000000014122E3A0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_000000014122E420
{
    virtual ~Deletable_000000014122E420();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_000000014122E420* g_0000000141D212C8;   // 0x0000000141D212C8
extern Deletable_000000014122E420* RoleState_default_instance_;   // 0x0000000141D212C0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Role_descriptor_;   // 0x0000000141E78B58
extern const ::google::protobuf::Descriptor* RoleState_descriptor_;   // 0x0000000141E78B70

void sub_000000014122E310(void* p1, void* p2);   // 0x000000014122E310
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frole_types_2eproto();   // 0x000000014122E490
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014122E3A0
void* sub_000000014122E3A0(void* p1, void* p2)
{
    sub_000000014122E310(p1, p2);
    Deletable_000000014122E420* pFirst = g_0000000141D212C8;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frole_types_2eproto();
        pFirst = g_0000000141D212C8;
    }
    void* pFirstName = (void*)Role_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_000000014122E420* pSecond = RoleState_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frole_types_2eproto();
        pSecond = RoleState_default_instance_;
    }
    void* pSecondName = (void*)RoleState_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
