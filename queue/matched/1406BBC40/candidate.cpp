struct Owned_1406A91E0
{
    virtual void* Destroy(unsigned int nFlags);
};

extern Owned_1406A91E0* LoadingScreenUpdated_default_instance_;   // 0x0000000141CEDB90
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LoadingScreenUpdated_descriptor_;   // 0x0000000141E090A8

void sub_00000001406BBBB0(void* p1, void* p2);   // 0x00000001406BBBB0
void protobuf_AddDesc_client_loading_screen_updated_2eproto();   // 0x00000001406BBCD0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406BBC40
void* sub_00000001406BBC40(void* p1, void* p2)
{
    sub_00000001406BBBB0(p1, p2);
    Owned_1406A91E0* pDescriptor = LoadingScreenUpdated_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_client_loading_screen_updated_2eproto();
        pDescriptor = LoadingScreenUpdated_default_instance_;
    }
    void* pName = (void*)LoadingScreenUpdated_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName, pDescriptor);
}
