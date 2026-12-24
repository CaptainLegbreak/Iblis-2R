// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141234D00
{
    virtual ~Deletable_0000000141234D00();
};

extern Deletable_0000000141234D00* CreateChannelServerOptions_default_instance_;   // 0x0000000141D212F8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateChannelServerOptions_reflection_;   // 0x0000000141E78BC8
extern Deletable_0000000141234D00* g_0000000141D212F0;   // 0x0000000141D212F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelStateOptions_reflection_;   // 0x0000000141E78BD0
extern Deletable_0000000141234D00* ChannelStateAssignment_default_instance_;   // 0x0000000141D21300
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelStateAssignment_reflection_;   // 0x0000000141E78BF0
extern Deletable_0000000141234D00* UpdateMemberStateOptions_default_instance_;   // 0x0000000141D21310
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateMemberStateOptions_reflection_;   // 0x0000000141E78BD8
extern Deletable_0000000141234D00* MemberStateAssignment_default_instance_;   // 0x0000000141D21308
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberStateAssignment_reflection_;   // 0x0000000141E78C00
extern Deletable_0000000141234D00* ActiveChannelDescription_default_instance_;   // 0x0000000141D212E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ActiveChannelDescription_reflection_;   // 0x0000000141E78C18

// 0x0000000141234D00
void sub_0000000141234D00()
{
    delete CreateChannelServerOptions_default_instance_;
    delete ((Deletable_0000000141234D00*)CreateChannelServerOptions_reflection_);
    delete g_0000000141D212F0;
    delete ((Deletable_0000000141234D00*)ChannelStateOptions_reflection_);
    delete ChannelStateAssignment_default_instance_;
    delete ((Deletable_0000000141234D00*)ChannelStateAssignment_reflection_);
    delete UpdateMemberStateOptions_default_instance_;
    delete ((Deletable_0000000141234D00*)UpdateMemberStateOptions_reflection_);
    delete MemberStateAssignment_default_instance_;
    delete ((Deletable_0000000141234D00*)MemberStateAssignment_reflection_);
    delete ActiveChannelDescription_default_instance_;
    delete ((Deletable_0000000141234D00*)ActiveChannelDescription_reflection_);
}
