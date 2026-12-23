struct Owned_140728070
{
    virtual ~Owned_140728070();
};

extern Owned_140728070* GameStarted_default_instance_;   // 0x0000000141DDCD88
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameStarted_reflection_;   // 0x0000000141EF82C0

// 0x0000000140728070
void sub_0000000140728070()
{
    delete GameStarted_default_instance_;
    delete static_cast<Owned_140728070*>((void*)GameStarted_reflection_);
}
