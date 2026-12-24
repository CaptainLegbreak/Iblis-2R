struct Owned_1406B8370
{
    virtual ~Owned_1406B8370();
};

extern Owned_1406B8370* GameStarted_default_instance_;   // 0x0000000141CEDB78
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameStarted_reflection_;   // 0x0000000141E09058

// 0x00000001406B8370
void sub_00000001406B8370()
{
    delete GameStarted_default_instance_;
    delete static_cast<Owned_1406B8370*>((void*)GameStarted_reflection_);
}
