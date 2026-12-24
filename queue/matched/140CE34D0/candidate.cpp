// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140CE34D0
{
    virtual ~Deletable_0000000140CE34D0();
};

extern Deletable_0000000140CE34D0* CompletedRespec_default_instance_;   // 0x0000000141CFC648
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CompletedRespec_reflection_;   // 0x0000000141E759F0
extern Deletable_0000000140CE34D0* CompletedRespec_RespecDetails_default_instance_;   // 0x0000000141CFC640
extern const ::google::protobuf::internal::GeneratedMessageReflection* CompletedRespec_RespecDetails_reflection_;   // 0x0000000141E75A10

// 0x0000000140CE34D0
void sub_0000000140CE34D0()
{
    delete CompletedRespec_default_instance_;
    delete ((Deletable_0000000140CE34D0*)CompletedRespec_reflection_);
    delete CompletedRespec_RespecDetails_default_instance_;
    delete ((Deletable_0000000140CE34D0*)CompletedRespec_RespecDetails_reflection_);
}
