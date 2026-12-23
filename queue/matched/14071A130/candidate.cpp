// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014071A130
{
    virtual ~Deletable_000000014071A130();
};

extern Deletable_000000014071A130* GameClientOpened_default_instance_;   // 0x0000000141DDCD38
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientOpened_reflection_;   // 0x0000000141EF81F0
extern Deletable_000000014071A130* g_0000000141DDCD30;   // 0x0000000141DDCD30
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientOpened_OpeningContext_reflection_;   // 0x0000000141EF81E0

// 0x000000014071A130
void sub_000000014071A130()
{
    delete GameClientOpened_default_instance_;
    delete ((Deletable_000000014071A130*)GameClientOpened_reflection_);
    delete g_0000000141DDCD30;
    delete ((Deletable_000000014071A130*)GameClientOpened_OpeningContext_reflection_);
}
