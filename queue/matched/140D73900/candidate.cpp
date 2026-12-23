struct Object_140D73900
{
    virtual ~Object_140D73900();
};

extern Object_140D73900* LobbyActivityChanged_default_instance_;   // 0x0000000141DEB8D0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LobbyActivityChanged_reflection_;   // 0x0000000141F64D68

// 0x0000000140D73900
void sub_0000000140D73900()
{
    delete LobbyActivityChanged_default_instance_;
    delete (Object_140D73900*)((void*)LobbyActivityChanged_reflection_);
}
