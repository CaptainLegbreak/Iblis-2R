// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014071D140
{
    virtual ~Deletable_000000014071D140();
};

extern Deletable_000000014071D140* SettingsUpdated_default_instance_;   // 0x0000000141DDCD40
extern Deletable_000000014071D140* SettingsUpdated_reflection_;   // 0x0000000141EF8220
extern Deletable_000000014071D140* g_0000000141DDCD48;   // 0x0000000141DDCD48
extern Deletable_000000014071D140* SettingsUpdated_SettingOption_reflection_;   // 0x0000000141EF8218

// 0x000000014071D140
void sub_000000014071D140()
{
    delete SettingsUpdated_default_instance_;
    delete SettingsUpdated_reflection_;
    delete g_0000000141DDCD48;
    delete SettingsUpdated_SettingOption_reflection_;
}
