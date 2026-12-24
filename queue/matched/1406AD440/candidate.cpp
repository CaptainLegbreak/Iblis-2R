// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406AD440
{
    virtual ~Deletable_00000001406AD440();
};

extern Deletable_00000001406AD440* SettingsUpdated_default_instance_;   // 0x0000000141CEDB30
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SettingsUpdated_reflection_;   // 0x0000000141E08FB8
extern Deletable_00000001406AD440* g_0000000141CEDB38;   // 0x0000000141CEDB38
extern const ::google::protobuf::internal::GeneratedMessageReflection* SettingsUpdated_SettingOption_reflection_;   // 0x0000000141E08FB0

// 0x00000001406AD440
void sub_00000001406AD440()
{
    delete SettingsUpdated_default_instance_;
    delete ((Deletable_00000001406AD440*)SettingsUpdated_reflection_);
    delete g_0000000141CEDB38;
    delete ((Deletable_00000001406AD440*)SettingsUpdated_SettingOption_reflection_);
}
