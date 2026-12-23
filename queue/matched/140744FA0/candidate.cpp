// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140744FA0
{
    virtual ~Deletable_0000000140744FA0();
};

extern Deletable_0000000140744FA0* ChangedInputMethod_default_instance_;   // 0x0000000141DDCE38
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChangedInputMethod_reflection_;   // 0x0000000141EF84A8
extern Deletable_0000000140744FA0* g_0000000141DDCE40;   // 0x0000000141DDCE40
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChangedInputMethod_InputMethodUsage_reflection_;   // 0x0000000141EF84B0

// 0x0000000140744FA0
void sub_0000000140744FA0()
{
    delete ChangedInputMethod_default_instance_;
    delete ((Deletable_0000000140744FA0*)ChangedInputMethod_reflection_);
    delete g_0000000141DDCE40;
    delete ((Deletable_0000000140744FA0*)ChangedInputMethod_InputMethodUsage_reflection_);
}
