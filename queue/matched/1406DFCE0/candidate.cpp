// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DFC50();   // 0x00000001406DFC50
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_system_cpu_2eproto();   // 0x00000001406DFD70
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_00000001406DFD30;
extern Object_00000001406DFD30* g_0000000141CEDC60;   // 0x0000000141CEDC60
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CpuDetails_descriptor_;   // 0x0000000141E092E0

// 0x00000001406DFCE0
void sub_00000001406DFCE0()
{
    sub_00000001406DFC50();
    if (!((void*)g_0000000141CEDC60))
    {
        protobuf_AddDesc_settings_system_cpu_2eproto();
    }
    void* pRecord = (void*)g_0000000141CEDC60;
    void* pKey = (void*)CpuDetails_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}
