struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

struct Owned_1406B1570
{
    virtual ~Owned_1406B1570();
};

extern Owned_1406B1570* BGSDisconnect_default_instance_;   // 0x0000000141CEDB50
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSDisconnect_descriptor_;   // 0x0000000141E09000

void sub_00000001406B1490(void* p1, void* p2);   // 0x00000001406B1490
void protobuf_AddDesc_network_bgs_disconnect_2eproto();   // 0x00000001406B15B0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406B1520
void* sub_00000001406B1520(void* p1, void* p2)
{
    sub_00000001406B1490(p1, p2);
    Owned_1406B1570* pDescriptor = BGSDisconnect_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_network_bgs_disconnect_2eproto();
        pDescriptor = BGSDisconnect_default_instance_;
    }
    void* pName = (void*)BGSDisconnect_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pDescriptor);
}
