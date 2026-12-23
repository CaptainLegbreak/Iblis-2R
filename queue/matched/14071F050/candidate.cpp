struct Owned_14071F050
{
    virtual ~Owned_14071F050();
};

extern Owned_14071F050* D2RServiceDisconnect_default_instance_;   // 0x0000000141DDCD50
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* D2RServiceDisconnect_reflection_;   // 0x0000000141EF8230

// 0x000000014071F050
void sub_000000014071F050()
{
    delete D2RServiceDisconnect_default_instance_;
    delete static_cast<Owned_14071F050*>((void*)D2RServiceDisconnect_reflection_);
}
