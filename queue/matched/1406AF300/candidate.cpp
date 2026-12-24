struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Owned_1406A91E0* D2RServiceDisconnect_default_instance_;   // 0x0000000141CEDB40
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* D2RServiceDisconnect_descriptor_;   // 0x0000000141E08FD0

void sub_00000001406AF270(void* p1, void* p2);   // 0x00000001406AF270
void protobuf_AddDesc_network_d2rservices_disconnect_2eproto();   // 0x00000001406AF390
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406AF300
void* sub_00000001406AF300(void* p1, void* p2)
{
    sub_00000001406AF270(p1, p2);
    Owned_1406A91E0* pDescriptor = D2RServiceDisconnect_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_network_d2rservices_disconnect_2eproto();
        pDescriptor = D2RServiceDisconnect_default_instance_;
    }
    void* pName = (void*)D2RServiceDisconnect_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName, pDescriptor);
}
