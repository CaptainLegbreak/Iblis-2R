// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406B9C80
{
    virtual ~Deletable_00000001406B9C80();
};

extern Deletable_00000001406B9C80* GameEnded_default_instance_;   // 0x0000000141CEDB80
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameEnded_reflection_;   // 0x0000000141E09088
extern Deletable_00000001406B9C80* g_0000000141CEDB88;   // 0x0000000141CEDB88
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameEnded_GameSessionDetails_reflection_;   // 0x0000000141E09080

// 0x00000001406B9C80
void sub_00000001406B9C80()
{
    delete GameEnded_default_instance_;
    delete ((Deletable_00000001406B9C80*)GameEnded_reflection_);
    delete g_0000000141CEDB88;
    delete ((Deletable_00000001406B9C80*)GameEnded_GameSessionDetails_reflection_);
}
