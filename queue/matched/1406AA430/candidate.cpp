// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406AA430
{
    virtual ~Deletable_00000001406AA430();
};

extern Deletable_00000001406AA430* GameClientOpened_default_instance_;   // 0x0000000141CEDB20
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientOpened_reflection_;   // 0x0000000141E08F88
extern Deletable_00000001406AA430* g_0000000141CEDB28;   // 0x0000000141CEDB28
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientOpened_OpeningContext_reflection_;   // 0x0000000141E08F78

// 0x00000001406AA430
void sub_00000001406AA430()
{
    delete GameClientOpened_default_instance_;
    delete ((Deletable_00000001406AA430*)GameClientOpened_reflection_);
    delete g_0000000141CEDB28;
    delete ((Deletable_00000001406AA430*)GameClientOpened_OpeningContext_reflection_);
}
