// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014075B2E0
{
    virtual ~Deletable_000000014075B2E0();
};

extern Deletable_000000014075B2E0* Item_default_instance_;   // 0x0000000141DDCEC8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Item_reflection_;   // 0x0000000141EF8648
extern Deletable_000000014075B2E0* g_0000000141DDCED0;   // 0x0000000141DDCED0
extern const ::google::protobuf::internal::GeneratedMessageReflection* InventoryState_reflection_;   // 0x0000000141EF8668

// 0x000000014075B2E0
void sub_000000014075B2E0()
{
    delete Item_default_instance_;
    delete ((Deletable_000000014075B2E0*)Item_reflection_);
    delete g_0000000141DDCED0;
    delete ((Deletable_000000014075B2E0*)InventoryState_reflection_);
}
