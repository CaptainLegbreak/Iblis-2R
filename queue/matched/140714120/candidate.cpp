// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};

extern Deletable_0000000140714120* GameClientClosed_default_instance_;   // 0x0000000141DDCD18
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientClosed_reflection_;   // 0x0000000141EF81A0
extern Deletable_0000000140714120* GameClientClosed_ClosingContext_default_instance_;   // 0x0000000141DDCD20
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientClosed_ClosingContext_reflection_;   // 0x0000000141EF81A8

// 0x0000000140714120
void sub_0000000140714120()
{
    delete GameClientClosed_default_instance_;
    delete ((Deletable_0000000140714120*)GameClientClosed_reflection_);
    delete GameClientClosed_ClosingContext_default_instance_;
    delete ((Deletable_0000000140714120*)GameClientClosed_ClosingContext_reflection_);
}
