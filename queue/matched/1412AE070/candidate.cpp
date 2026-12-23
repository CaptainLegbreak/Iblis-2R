// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412AE070
{
    virtual ~Deletable_00000001412AE070();
};

extern Deletable_00000001412AE070* SubscribeNotification_default_instance_;   // 0x0000000141E104C8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeNotification_reflection_;   // 0x0000000141F67D80
extern Deletable_00000001412AE070* StateChangedNotification_default_instance_;   // 0x0000000141E104D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* StateChangedNotification_reflection_;   // 0x0000000141F67D98

// 0x00000001412AE070
void sub_00000001412AE070()
{
    delete SubscribeNotification_default_instance_;
    delete ((Deletable_00000001412AE070*)SubscribeNotification_reflection_);
    delete StateChangedNotification_default_instance_;
    delete ((Deletable_00000001412AE070*)StateChangedNotification_reflection_);
}
