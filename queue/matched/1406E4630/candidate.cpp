// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406E45A0();   // 0x00000001406E45A0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_system_memory_2eproto();   // 0x00000001406E46C0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_00000001406E4680;
extern Object_00000001406E4680* g_0000000141CEDC80;   // 0x0000000141CEDC80
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* MemoryDetails_descriptor_;   // 0x0000000141E09350

// 0x00000001406E4630
void sub_00000001406E4630()
{
    sub_00000001406E45A0();
    if (!((void*)g_0000000141CEDC80))
    {
        protobuf_AddDesc_settings_system_memory_2eproto();
    }
    void* pRecord = (void*)g_0000000141CEDC80;
    void* pKey = (void*)MemoryDetails_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}
