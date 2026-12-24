// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014117A5F0
{
    virtual ~Deletable_000000014117A5F0();
};

extern Deletable_000000014117A5F0* WhisperNotification_default_instance_;   // 0x0000000141D20C00
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* WhisperNotification_reflection_;   // 0x0000000141E77C58
extern Deletable_000000014117A5F0* WhisperEchoNotification_default_instance_;   // 0x0000000141D20BF0
extern const ::google::protobuf::internal::GeneratedMessageReflection* WhisperEchoNotification_reflection_;   // 0x0000000141E77CA0
extern Deletable_000000014117A5F0* TypingIndicatorNotification_default_instance_;   // 0x0000000141D20BD8
extern const ::google::protobuf::internal::GeneratedMessageReflection* TypingIndicatorNotification_reflection_;   // 0x0000000141E77C68
extern Deletable_000000014117A5F0* AdvanceViewTimeNotification_default_instance_;   // 0x0000000141D20BE0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AdvanceViewTimeNotification_reflection_;   // 0x0000000141E77C88
extern Deletable_000000014117A5F0* WhisperUpdatedNotification_default_instance_;   // 0x0000000141D20BF8
extern const ::google::protobuf::internal::GeneratedMessageReflection* WhisperUpdatedNotification_reflection_;   // 0x0000000141E77C70
extern Deletable_000000014117A5F0* AdvanceClearTimeNotification_default_instance_;   // 0x0000000141D20BE8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AdvanceClearTimeNotification_reflection_;   // 0x0000000141E77C78

// 0x000000014117A5F0
void sub_000000014117A5F0()
{
    delete WhisperNotification_default_instance_;
    delete ((Deletable_000000014117A5F0*)WhisperNotification_reflection_);
    delete WhisperEchoNotification_default_instance_;
    delete ((Deletable_000000014117A5F0*)WhisperEchoNotification_reflection_);
    delete TypingIndicatorNotification_default_instance_;
    delete ((Deletable_000000014117A5F0*)TypingIndicatorNotification_reflection_);
    delete AdvanceViewTimeNotification_default_instance_;
    delete ((Deletable_000000014117A5F0*)AdvanceViewTimeNotification_reflection_);
    delete WhisperUpdatedNotification_default_instance_;
    delete ((Deletable_000000014117A5F0*)WhisperUpdatedNotification_reflection_);
    delete AdvanceClearTimeNotification_default_instance_;
    delete ((Deletable_000000014117A5F0*)AdvanceClearTimeNotification_reflection_);
}
