struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Owned_140718EE0* D2RServicesLoginAttempt_default_instance_;   // 0x0000000141DDCD28
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* D2RServicesLoginAttempt_descriptor_;   // 0x0000000141EF81C0

void sub_0000000140718E00(void* p1, void* p2);   // 0x0000000140718E00
void protobuf_AddDesc_network_d2rservices_login_attempt_2eproto();   // 0x0000000140718F20
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140718E90
void* sub_0000000140718E90(void* p1, void* p2)
{
    sub_0000000140718E00(p1, p2);
    Owned_140718EE0* pDescriptor = D2RServicesLoginAttempt_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_network_d2rservices_login_attempt_2eproto();
        pDescriptor = D2RServicesLoginAttempt_default_instance_;
    }
    void* pName = (void*)D2RServicesLoginAttempt_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
