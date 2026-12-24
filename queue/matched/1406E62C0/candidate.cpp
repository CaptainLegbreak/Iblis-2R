void sub_00000001406E6230(void* p1, void* p2);   // 0x00000001406E6230
void protobuf_AddDesc_settings_system_gpu_2eproto();   // 0x00000001406E6350
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pManager, void* pKey, Owned_1406A91E0* pValue);   // 0x00000001409F03A0
extern void* GpuDetails_default_instance_;   // 0x0000000141CEDC90
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GpuDetails_descriptor_;   // 0x0000000141E09370

// 0x00000001406E62C0
void sub_00000001406E62C0(void* p1, void* p2)
{
    sub_00000001406E6230(p1, p2);
    void* pValue = GpuDetails_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_settings_system_gpu_2eproto();
        pValue = GpuDetails_default_instance_;
    }
    void* pKey = (void*)GpuDetails_descriptor_;
    void* pManager = sub_00000001409F0070();
    sub_00000001409F03A0(pManager, pKey, (Owned_1406A91E0*)pValue);
}
