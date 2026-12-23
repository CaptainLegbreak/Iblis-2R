// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412290C0
{
    virtual ~Deletable_00000001412290C0();
};

extern Deletable_00000001412290C0* g_0000000141E0FFD8;   // 0x0000000141E0FFD8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockedPlayer_reflection_;   // 0x0000000141F67290
extern Deletable_00000001412290C0* g_0000000141E0FFD0;   // 0x0000000141E0FFD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockPlayerOptions_reflection_;   // 0x0000000141F67298
extern Deletable_00000001412290C0* g_0000000141E0FFC0;   // 0x0000000141E0FFC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnblockPlayerOptions_reflection_;   // 0x0000000141F672A8
extern Deletable_00000001412290C0* g_0000000141E0FFC8;   // 0x0000000141E0FFC8
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnblockPlayerAssignment_reflection_;   // 0x0000000141F67268
extern Deletable_00000001412290C0* g_0000000141E0FFB8;   // 0x0000000141E0FFB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockListState_reflection_;   // 0x0000000141F67260

// 0x00000001412290C0
void sub_00000001412290C0()
{
    delete g_0000000141E0FFD8;
    delete ((Deletable_00000001412290C0*)BlockedPlayer_reflection_);
    delete g_0000000141E0FFD0;
    delete ((Deletable_00000001412290C0*)BlockPlayerOptions_reflection_);
    delete g_0000000141E0FFC0;
    delete ((Deletable_00000001412290C0*)UnblockPlayerOptions_reflection_);
    delete g_0000000141E0FFC8;
    delete ((Deletable_00000001412290C0*)UnblockPlayerAssignment_reflection_);
    delete g_0000000141E0FFB8;
    delete ((Deletable_00000001412290C0*)BlockListState_reflection_);
}
