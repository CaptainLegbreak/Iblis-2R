struct Object_140CEF630
{
    virtual ~Object_140CEF630();
};

extern Object_140CEF630* LobbyActivityChanged_default_instance_;   // 0x0000000141CFC6A0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LobbyActivityChanged_reflection_;   // 0x0000000141E75AF8

// 0x0000000140CEF630
void sub_0000000140CEF630()
{
    delete LobbyActivityChanged_default_instance_;
    delete (Object_140CEF630*)((void*)LobbyActivityChanged_reflection_);
}
