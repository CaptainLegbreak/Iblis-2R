struct Owned_1406B1570
{
    virtual ~Owned_1406B1570();
};

extern Owned_1406B1570* BGSDisconnect_default_instance_;   // 0x0000000141CEDB50
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSDisconnect_reflection_;   // 0x0000000141E08FF0

// 0x00000001406B1570
void sub_00000001406B1570()
{
    delete BGSDisconnect_default_instance_;
    delete static_cast<Owned_1406B1570*>((void*)BGSDisconnect_reflection_);
}
