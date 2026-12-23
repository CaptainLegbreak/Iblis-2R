struct Owned_14071F050
{
    virtual ~Owned_14071F050();
};

extern Owned_14071F050* D2RServiceDisconnect_default_instance_;   // 0x0000000141DDCD50
extern void* D2RServiceDisconnect_descriptor_;   // 0x0000000141EF8238

void sub_000000014071EF70(void* p1, void* p2);   // 0x000000014071EF70
void protobuf_AddDesc_network_d2rservices_disconnect_2eproto();   // 0x000000014071F090
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_14071F050* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014071F000
void* sub_000000014071F000(void* p1, void* p2)
{
    sub_000000014071EF70(p1, p2);
    Owned_14071F050* pDescriptor = D2RServiceDisconnect_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_network_d2rservices_disconnect_2eproto();
        pDescriptor = D2RServiceDisconnect_default_instance_;
    }
    void* pName = D2RServiceDisconnect_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
