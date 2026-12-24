// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406A4420
{
    virtual ~Deletable_00000001406A4420();
};

extern Deletable_00000001406A4420* GameClientClosed_default_instance_;   // 0x0000000141CEDB08
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientClosed_reflection_;   // 0x0000000141E08F38
extern Deletable_00000001406A4420* GameClientClosed_ClosingContext_default_instance_;   // 0x0000000141CEDB10
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientClosed_ClosingContext_reflection_;   // 0x0000000141E08F40

// 0x00000001406A4420
void sub_00000001406A4420()
{
    delete GameClientClosed_default_instance_;
    delete ((Deletable_00000001406A4420*)GameClientClosed_reflection_);
    delete GameClientClosed_ClosingContext_default_instance_;
    delete ((Deletable_00000001406A4420*)GameClientClosed_ClosingContext_reflection_);
}
