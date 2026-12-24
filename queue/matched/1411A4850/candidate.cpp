// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411A4850
{
    virtual ~Deletable_00000001411A4850();
};

extern Deletable_00000001411A4850* g_0000000141D20DB0;   // 0x0000000141D20DB0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockedPlayer_reflection_;   // 0x0000000141E78020
extern Deletable_00000001411A4850* g_0000000141D20D90;   // 0x0000000141D20D90
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockPlayerOptions_reflection_;   // 0x0000000141E78028
extern Deletable_00000001411A4850* g_0000000141D20DA8;   // 0x0000000141D20DA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnblockPlayerOptions_reflection_;   // 0x0000000141E78038
extern Deletable_00000001411A4850* g_0000000141D20DA0;   // 0x0000000141D20DA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnblockPlayerAssignment_reflection_;   // 0x0000000141E77FF8
extern Deletable_00000001411A4850* g_0000000141D20D98;   // 0x0000000141D20D98
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockListState_reflection_;   // 0x0000000141E77FF0

// 0x00000001411A4850
void sub_00000001411A4850()
{
    delete g_0000000141D20DB0;
    delete ((Deletable_00000001411A4850*)BlockedPlayer_reflection_);
    delete g_0000000141D20D90;
    delete ((Deletable_00000001411A4850*)BlockPlayerOptions_reflection_);
    delete g_0000000141D20DA8;
    delete ((Deletable_00000001411A4850*)UnblockPlayerOptions_reflection_);
    delete g_0000000141D20DA0;
    delete ((Deletable_00000001411A4850*)UnblockPlayerAssignment_reflection_);
    delete g_0000000141D20D98;
    delete ((Deletable_00000001411A4850*)BlockListState_reflection_);
}
