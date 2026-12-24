// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406BF8E0
{
    virtual ~Deletable_00000001406BF8E0();
};

extern Deletable_00000001406BF8E0* PlayerDied_default_instance_;   // 0x0000000141CEDBA8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerDied_reflection_;   // 0x0000000141E090E8
extern Deletable_00000001406BF8E0* g_0000000141CEDBB0;   // 0x0000000141CEDBB0
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerDied_PlayerDeathDetails_reflection_;   // 0x0000000141E090D8

// 0x00000001406BF8E0
void sub_00000001406BF8E0()
{
    delete PlayerDied_default_instance_;
    delete ((Deletable_00000001406BF8E0*)PlayerDied_reflection_);
    delete g_0000000141CEDBB0;
    delete ((Deletable_00000001406BF8E0*)PlayerDied_PlayerDeathDetails_reflection_);
}
