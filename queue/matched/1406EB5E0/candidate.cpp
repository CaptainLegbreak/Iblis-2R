// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406EB5E0
{
    virtual ~Deletable_00000001406EB5E0();
};

extern Deletable_00000001406EB5E0* Item_default_instance_;   // 0x0000000141CEDCC0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Item_reflection_;   // 0x0000000141E093E0
extern Deletable_00000001406EB5E0* g_0000000141CEDCB8;   // 0x0000000141CEDCB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* InventoryState_reflection_;   // 0x0000000141E09400

// 0x00000001406EB5E0
void sub_00000001406EB5E0()
{
    delete Item_default_instance_;
    delete ((Deletable_00000001406EB5E0*)Item_reflection_);
    delete g_0000000141CEDCB8;
    delete ((Deletable_00000001406EB5E0*)InventoryState_reflection_);
}
