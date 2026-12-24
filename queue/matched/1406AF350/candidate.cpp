struct Owned_1406AF350
{
    virtual ~Owned_1406AF350();
};

extern Owned_1406AF350* D2RServiceDisconnect_default_instance_;   // 0x0000000141CEDB40
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* D2RServiceDisconnect_reflection_;   // 0x0000000141E08FC8

// 0x00000001406AF350
void sub_00000001406AF350()
{
    delete D2RServiceDisconnect_default_instance_;
    delete static_cast<Owned_1406AF350*>((void*)D2RServiceDisconnect_reflection_);
}
