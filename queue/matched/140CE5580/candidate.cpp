// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140CE5580
{
    virtual ~Deletable_0000000140CE5580();
};

extern Deletable_0000000140CE5580* PlayerActivityChanged_default_instance_;   // 0x0000000141CFC650
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerActivityChanged_reflection_;   // 0x0000000141E75A30
extern Deletable_0000000140CE5580* g_0000000141CFC658;   // 0x0000000141CFC658
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerActivityChanged_SegmentDetails_reflection_;   // 0x0000000141E75A38

// 0x0000000140CE5580
void sub_0000000140CE5580()
{
    delete PlayerActivityChanged_default_instance_;
    delete ((Deletable_0000000140CE5580*)PlayerActivityChanged_reflection_);
    delete g_0000000141CFC658;
    delete ((Deletable_0000000140CE5580*)PlayerActivityChanged_SegmentDetails_reflection_);
}
