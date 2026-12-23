// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_00000001407542A0();   // 0x00000001407542A0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_system_memory_2eproto();   // 0x00000001407543C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct Object_0000000140754380;
extern Object_0000000140754380* g_0000000141DDCE90;   // 0x0000000141DDCE90
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* MemoryDetails_descriptor_;   // 0x0000000141EF85B8

// 0x0000000140754330
void sub_0000000140754330()
{
    sub_00000001407542A0();
    if (!((void*)g_0000000141DDCE90))
    {
        protobuf_AddDesc_settings_system_memory_2eproto();
    }
    void* pRecord = (void*)g_0000000141DDCE90;
    void* pKey = (void*)MemoryDetails_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, (Owned_140718EE0*)pRecord);
}
