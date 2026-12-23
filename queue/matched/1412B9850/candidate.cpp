// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412B9850
{
    virtual ~Deletable_00000001412B9850();
};

extern Deletable_00000001412B9850* CreateChannelServerOptions_default_instance_;   // 0x0000000141E10518
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CreateChannelServerOptions_reflection_;   // 0x0000000141F67E38
extern Deletable_00000001412B9850* g_0000000141E10520;   // 0x0000000141E10520
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelStateOptions_reflection_;   // 0x0000000141F67E40
extern Deletable_00000001412B9850* ChannelStateAssignment_default_instance_;   // 0x0000000141E10510
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelStateAssignment_reflection_;   // 0x0000000141F67E60
extern Deletable_00000001412B9850* UpdateMemberStateOptions_default_instance_;   // 0x0000000141E10530
extern const ::google::protobuf::internal::GeneratedMessageReflection* UpdateMemberStateOptions_reflection_;   // 0x0000000141F67E48
extern Deletable_00000001412B9850* MemberStateAssignment_default_instance_;   // 0x0000000141E10538
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberStateAssignment_reflection_;   // 0x0000000141F67E70
extern Deletable_00000001412B9850* ActiveChannelDescription_default_instance_;   // 0x0000000141E10528
extern const ::google::protobuf::internal::GeneratedMessageReflection* ActiveChannelDescription_reflection_;   // 0x0000000141F67E88

// 0x00000001412B9850
void sub_00000001412B9850()
{
    delete CreateChannelServerOptions_default_instance_;
    delete ((Deletable_00000001412B9850*)CreateChannelServerOptions_reflection_);
    delete g_0000000141E10520;
    delete ((Deletable_00000001412B9850*)ChannelStateOptions_reflection_);
    delete ChannelStateAssignment_default_instance_;
    delete ((Deletable_00000001412B9850*)ChannelStateAssignment_reflection_);
    delete UpdateMemberStateOptions_default_instance_;
    delete ((Deletable_00000001412B9850*)UpdateMemberStateOptions_reflection_);
    delete MemberStateAssignment_default_instance_;
    delete ((Deletable_00000001412B9850*)MemberStateAssignment_reflection_);
    delete ActiveChannelDescription_default_instance_;
    delete ((Deletable_00000001412B9850*)ActiveChannelDescription_reflection_);
}
