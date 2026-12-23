// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014071D140
{
    virtual ~Deletable_000000014071D140();
};

extern Deletable_000000014071D140* SettingsUpdated_default_instance_;   // 0x0000000141DDCD40
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SettingsUpdated_reflection_;   // 0x0000000141EF8220
extern Deletable_000000014071D140* g_0000000141DDCD48;   // 0x0000000141DDCD48
extern const ::google::protobuf::internal::GeneratedMessageReflection* SettingsUpdated_SettingOption_reflection_;   // 0x0000000141EF8218

// 0x000000014071D140
void sub_000000014071D140()
{
    delete SettingsUpdated_default_instance_;
    delete ((Deletable_000000014071D140*)SettingsUpdated_reflection_);
    delete g_0000000141DDCD48;
    delete ((Deletable_000000014071D140*)SettingsUpdated_SettingOption_reflection_);
}
