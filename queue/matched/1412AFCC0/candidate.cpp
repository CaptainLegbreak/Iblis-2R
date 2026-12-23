// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412AFCC0
{
    virtual ~Deletable_00000001412AFCC0();
};

extern Deletable_00000001412AFCC0* g_0000000141E104D8;   // 0x0000000141E104D8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockedPlayerAddedNotification_reflection_;   // 0x0000000141F67DB0
extern Deletable_00000001412AFCC0* g_0000000141E104E0;   // 0x0000000141E104E0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockedPlayerRemovedNotification_reflection_;   // 0x0000000141F67DA0

// 0x00000001412AFCC0
void sub_00000001412AFCC0()
{
    delete g_0000000141E104D8;
    delete ((Deletable_00000001412AFCC0*)BlockedPlayerAddedNotification_reflection_);
    delete g_0000000141E104E0;
    delete ((Deletable_00000001412AFCC0*)BlockedPlayerRemovedNotification_reflection_);
}
