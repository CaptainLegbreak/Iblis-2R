// protobuf 2.x generated protobuf_RegisterTypes() for a .proto file with two messages: assigns the descriptors once,
// then registers each message's default instance with the generated message factory.

// GeneratedMessageFactory::singleton()
void* sub_0000000140A69D80();   // 0x0000000140A69D80
// GeneratedMessageFactory::RegisterType(descriptor, prototype)
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, void* pPrototype);   // 0x0000000140A6A0B0
// iblis: differs the third argument here is a message prototype (a generated default instance), not the owned descriptor other callers pass

// protobuf_AssignDescriptorsOnce()
void sub_00000001411C5170();   // 0x00000001411C5170
// iblis: differs called with no arguments: the retail call sets up no argument registers
// protobuf_AddDesc()
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x00000001411C52E0
// the first message's default instance, created on first use
void* sub_00000001411C5690();   // 0x00000001411C5690

// the first message's descriptor
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* EntityId_descriptor_;   // 0x0000000141F66960
// the second message's descriptor
extern const ::google::protobuf::Descriptor* Identity_descriptor_;   // 0x0000000141F66970
// the second message's default instance
extern void* Identity_default_instance_;   // 0x0000000141E0FB78

inline void InternalRegisterGeneratedMessage_1411C5200(void* pDescriptor, void* pMessage)
{
    void* pFactory = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pFactory, pDescriptor, pMessage);
}

inline void* SecondDefaultInstance_1411C5200()
{
    if (Identity_default_instance_ == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    return Identity_default_instance_;
}

// 0x00000001411C5200
void sub_00000001411C5200(const void* pFileName)
{
    sub_00000001411C5170();
    InternalRegisterGeneratedMessage_1411C5200((void*)EntityId_descriptor_, sub_00000001411C5690());
    InternalRegisterGeneratedMessage_1411C5200((void*)Identity_descriptor_, SecondDefaultInstance_1411C5200());
}
