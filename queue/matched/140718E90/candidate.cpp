struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Owned_140718EE0* g_0000000141DDCD28;   // 0x0000000141DDCD28
extern void* g_0000000141EF81C0;   // 0x0000000141EF81C0

void sub_0000000140718E00(void* p1, void* p2);   // 0x0000000140718E00
void protobuf_AddDesc_network_d2rservices_login_attempt_2eproto();   // 0x0000000140718F20
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140718E90
void* sub_0000000140718E90(void* p1, void* p2)
{
    sub_0000000140718E00(p1, p2);
    Owned_140718EE0* pDescriptor = g_0000000141DDCD28;
    if (!pDescriptor)
    {
        protobuf_AddDesc_network_d2rservices_login_attempt_2eproto();
        pDescriptor = g_0000000141DDCD28;
    }
    void* pName = g_0000000141EF81C0;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
