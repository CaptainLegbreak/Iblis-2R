struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

struct Owned_140721270
{
    virtual ~Owned_140721270();
};

extern Owned_140721270* BGSDisconnect_default_instance_;   // 0x0000000141DDCD60
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSDisconnect_descriptor_;   // 0x0000000141EF8268

void sub_0000000140721190(void* p1, void* p2);   // 0x0000000140721190
void protobuf_AddDesc_network_bgs_disconnect_2eproto();   // 0x00000001407212B0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140721220
void* sub_0000000140721220(void* p1, void* p2)
{
    sub_0000000140721190(p1, p2);
    Owned_140721270* pDescriptor = BGSDisconnect_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_network_bgs_disconnect_2eproto();
        pDescriptor = BGSDisconnect_default_instance_;
    }
    void* pName = (void*)BGSDisconnect_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pDescriptor);
}
