struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Owned_1406A91E0* D2RServicesLoginAttempt_default_instance_;   // 0x0000000141CEDB18
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* D2RServicesLoginAttempt_descriptor_;   // 0x0000000141E08F58

void sub_00000001406A9100(void* p1, void* p2);   // 0x00000001406A9100
void protobuf_AddDesc_network_d2rservices_login_attempt_2eproto();   // 0x00000001406A9220
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406A9190
void* sub_00000001406A9190(void* p1, void* p2)
{
    sub_00000001406A9100(p1, p2);
    Owned_1406A91E0* pDescriptor = D2RServicesLoginAttempt_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_network_d2rservices_login_attempt_2eproto();
        pDescriptor = D2RServicesLoginAttempt_default_instance_;
    }
    void* pName = (void*)D2RServicesLoginAttempt_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName, pDescriptor);
}
