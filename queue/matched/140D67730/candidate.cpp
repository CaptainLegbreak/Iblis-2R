// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140D67730
{
    virtual ~Deletable_0000000140D67730();
};

extern Deletable_0000000140D67730* CompletedRespec_default_instance_;   // 0x0000000141DEB878
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CompletedRespec_reflection_;   // 0x0000000141F64C60
extern Deletable_0000000140D67730* CompletedRespec_RespecDetails_default_instance_;   // 0x0000000141DEB870
extern const ::google::protobuf::internal::GeneratedMessageReflection* CompletedRespec_RespecDetails_reflection_;   // 0x0000000141F64C80

// 0x0000000140D67730
void sub_0000000140D67730()
{
    delete CompletedRespec_default_instance_;
    delete ((Deletable_0000000140D67730*)CompletedRespec_reflection_);
    delete CompletedRespec_RespecDetails_default_instance_;
    delete ((Deletable_0000000140D67730*)CompletedRespec_RespecDetails_reflection_);
}
