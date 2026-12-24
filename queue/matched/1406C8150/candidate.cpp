// 0x00000001406C8150  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406C81D0
{
    virtual ~Deletable_00000001406C81D0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406C81D0* KeybindingsUpdated_default_instance_;   // 0x0000000141CEDBD8
extern Deletable_00000001406C81D0* g_0000000141CEDBD0;   // 0x0000000141CEDBD0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* KeybindingsUpdated_descriptor_;   // 0x0000000141E09168
extern const ::google::protobuf::Descriptor* KeybindingsUpdated_KeybindingCommand_descriptor_;   // 0x0000000141E09158

void sub_00000001406C80C0(void* p1, void* p2);   // 0x00000001406C80C0
void protobuf_AddDesc_client_keybindings_updated_2eproto();   // 0x00000001406C8240
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406C8150
void* sub_00000001406C8150(void* p1, void* p2)
{
    sub_00000001406C80C0(p1, p2);
    Deletable_00000001406C81D0* pFirst = KeybindingsUpdated_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_client_keybindings_updated_2eproto();
        pFirst = KeybindingsUpdated_default_instance_;
    }
    void* pFirstName = (void*)KeybindingsUpdated_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406C81D0* pSecond = g_0000000141CEDBD0;
    if (!pSecond)
    {
        protobuf_AddDesc_client_keybindings_updated_2eproto();
        pSecond = g_0000000141CEDBD0;
    }
    void* pSecondName = (void*)KeybindingsUpdated_KeybindingCommand_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
