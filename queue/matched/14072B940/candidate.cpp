struct Owned_140718EE0
{
    virtual void* Destroy(unsigned int nFlags);
};

extern Owned_140718EE0* LoadingScreenUpdated_default_instance_;   // 0x0000000141DDCDA0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LoadingScreenUpdated_descriptor_;   // 0x0000000141EF8310

void sub_000000014072B8B0(void* p1, void* p2);   // 0x000000014072B8B0
void protobuf_AddDesc_client_loading_screen_updated_2eproto();   // 0x000000014072B9D0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014072B940
void* sub_000000014072B940(void* p1, void* p2)
{
    sub_000000014072B8B0(p1, p2);
    Owned_140718EE0* pDescriptor = LoadingScreenUpdated_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_client_loading_screen_updated_2eproto();
        pDescriptor = LoadingScreenUpdated_default_instance_;
    }
    void* pName = (void*)LoadingScreenUpdated_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, pDescriptor);
}
