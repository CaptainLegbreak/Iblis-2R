// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406D52A0
{
    virtual ~Deletable_00000001406D52A0();
};

extern Deletable_00000001406D52A0* ChangedInputMethod_default_instance_;   // 0x0000000141CEDC28
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChangedInputMethod_reflection_;   // 0x0000000141E09240
extern Deletable_00000001406D52A0* g_0000000141CEDC30;   // 0x0000000141CEDC30
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChangedInputMethod_InputMethodUsage_reflection_;   // 0x0000000141E09248

// 0x00000001406D52A0
void sub_00000001406D52A0()
{
    delete ChangedInputMethod_default_instance_;
    delete ((Deletable_00000001406D52A0*)ChangedInputMethod_reflection_);
    delete g_0000000141CEDC30;
    delete ((Deletable_00000001406D52A0*)ChangedInputMethod_InputMethodUsage_reflection_);
}
