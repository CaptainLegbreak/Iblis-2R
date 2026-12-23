// 0x0000000140737E50  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140737ED0
{
    virtual ~Deletable_0000000140737ED0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140737ED0* KeybindingsUpdated_default_instance_;   // 0x0000000141DDCDE0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140737ED0* g_0000000141DDCDE8;   // 0x0000000141DDCDE8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* KeybindingsUpdated_descriptor_;   // 0x0000000141EF83D0
extern void* KeybindingsUpdated_KeybindingCommand_descriptor_;   // 0x0000000141EF83C0

void sub_0000000140737DC0(void* p1, void* p2);   // 0x0000000140737DC0
void protobuf_AddDesc_client_keybindings_updated_2eproto();   // 0x0000000140737F40
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140737E50
void* sub_0000000140737E50(void* p1, void* p2)
{
    sub_0000000140737DC0(p1, p2);
    Deletable_0000000140737ED0* pFirst = KeybindingsUpdated_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_client_keybindings_updated_2eproto();
        pFirst = KeybindingsUpdated_default_instance_;
    }
    void* pFirstName = KeybindingsUpdated_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140737ED0* pSecond = g_0000000141DDCDE8;
    if (!pSecond)
    {
        protobuf_AddDesc_client_keybindings_updated_2eproto();
        pSecond = g_0000000141DDCDE8;
    }
    void* pSecondName = KeybindingsUpdated_KeybindingCommand_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
