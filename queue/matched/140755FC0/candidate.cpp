void sub_0000000140755F30(void* p1, void* p2);   // 0x0000000140755F30
void protobuf_AddDesc_settings_system_gpu_2eproto();   // 0x0000000140756050
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
extern void* GpuDetails_default_instance_;   // 0x0000000141DDCEA0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GpuDetails_descriptor_;   // 0x0000000141EF85D8

// 0x0000000140755FC0
void sub_0000000140755FC0(void* p1, void* p2)
{
    sub_0000000140755F30(p1, p2);
    void* pValue = GpuDetails_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_settings_system_gpu_2eproto();
        pValue = GpuDetails_default_instance_;
    }
    void* pKey = (void*)GpuDetails_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}
