// protobuf 2.x generated protobuf_RegisterTypes() for a .proto file with two messages: assigns the descriptors once,
// then registers each message's default instance with the generated message factory.

// GeneratedMessageFactory::singleton()
void* sub_00000001409F0070();   // 0x00000001409F0070
// GeneratedMessageFactory::RegisterType(descriptor, prototype)
void* sub_00000001409F03A0(void* pRegistry, void* pName, void* pPrototype);   // 0x00000001409F03A0
// iblis: differs the third argument here is a message prototype (a generated default instance), not the owned descriptor other callers pass

// protobuf_AssignDescriptorsOnce()
void sub_0000000141140A10();   // 0x0000000141140A10
// iblis: differs called with no arguments: the retail call sets up no argument registers
// protobuf_AddDesc()
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x0000000141140B80
// the first message's default instance, created on first use
void* sub_0000000141140F30();   // 0x0000000141140F30

// the first message's descriptor
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* EntityId_descriptor_;   // 0x0000000141E776F0
// the second message's descriptor
extern const ::google::protobuf::Descriptor* Identity_descriptor_;   // 0x0000000141E77700
// the second message's default instance
extern void* Identity_default_instance_;   // 0x0000000141D20950

inline void InternalRegisterGeneratedMessage_141140AA0(void* pDescriptor, void* pMessage)
{
    void* pFactory = sub_00000001409F0070();
    sub_00000001409F03A0(pFactory, pDescriptor, pMessage);
}

inline void* SecondDefaultInstance_141140AA0()
{
    if (Identity_default_instance_ == nullptr)
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    return Identity_default_instance_;
}

// 0x0000000141140AA0
void sub_0000000141140AA0(const void* pFileName)
{
    sub_0000000141140A10();
    InternalRegisterGeneratedMessage_141140AA0((void*)EntityId_descriptor_, sub_0000000141140F30());
    InternalRegisterGeneratedMessage_141140AA0((void*)Identity_descriptor_, SecondDefaultInstance_141140AA0());
}
