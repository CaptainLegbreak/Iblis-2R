// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411A2210
{
    virtual ~Deletable_00000001411A2210();
};

extern Deletable_00000001411A2210* g_0000000141D20D80;   // 0x0000000141D20D80
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ContentHandle_reflection_;   // 0x0000000141E77FD8
extern Deletable_00000001411A2210* TitleIconContentHandle_default_instance_;   // 0x0000000141D20D88
extern const ::google::protobuf::internal::GeneratedMessageReflection* TitleIconContentHandle_reflection_;   // 0x0000000141E77FE8

// 0x00000001411A2210
void sub_00000001411A2210()
{
    delete g_0000000141D20D80;
    delete ((Deletable_00000001411A2210*)ContentHandle_reflection_);
    delete TitleIconContentHandle_default_instance_;
    delete ((Deletable_00000001411A2210*)TitleIconContentHandle_reflection_);
}
