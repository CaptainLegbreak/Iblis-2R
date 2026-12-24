// 0x00000001406AD3C0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406AD440
{
    virtual ~Deletable_00000001406AD440();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406AD440* SettingsUpdated_default_instance_;   // 0x0000000141CEDB30
extern Deletable_00000001406AD440* g_0000000141CEDB38;   // 0x0000000141CEDB38
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SettingsUpdated_descriptor_;   // 0x0000000141E08FA8
extern const ::google::protobuf::Descriptor* SettingsUpdated_SettingOption_descriptor_;   // 0x0000000141E08FA0

void sub_00000001406AD330(void* p1, void* p2);   // 0x00000001406AD330
void protobuf_AddDesc_client_settings_updated_2eproto();   // 0x00000001406AD4B0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406AD3C0
void* sub_00000001406AD3C0(void* p1, void* p2)
{
    sub_00000001406AD330(p1, p2);
    Deletable_00000001406AD440* pFirst = SettingsUpdated_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_client_settings_updated_2eproto();
        pFirst = SettingsUpdated_default_instance_;
    }
    void* pFirstName = (void*)SettingsUpdated_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406AD440* pSecond = g_0000000141CEDB38;
    if (!pSecond)
    {
        protobuf_AddDesc_client_settings_updated_2eproto();
        pSecond = g_0000000141CEDB38;
    }
    void* pSecondName = (void*)SettingsUpdated_SettingOption_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
