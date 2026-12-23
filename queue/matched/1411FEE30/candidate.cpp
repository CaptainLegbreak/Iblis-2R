// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411FEE30
{
    virtual ~Deletable_00000001411FEE30();
};

extern Deletable_00000001411FEE30* WhisperNotification_default_instance_;   // 0x0000000141E0FE10
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* WhisperNotification_reflection_;   // 0x0000000141F66EC8
extern Deletable_00000001411FEE30* WhisperEchoNotification_default_instance_;   // 0x0000000141E0FE08
extern const ::google::protobuf::internal::GeneratedMessageReflection* WhisperEchoNotification_reflection_;   // 0x0000000141F66F10
extern Deletable_00000001411FEE30* TypingIndicatorNotification_default_instance_;   // 0x0000000141E0FE20
extern const ::google::protobuf::internal::GeneratedMessageReflection* TypingIndicatorNotification_reflection_;   // 0x0000000141F66ED8
extern Deletable_00000001411FEE30* AdvanceViewTimeNotification_default_instance_;   // 0x0000000141E0FE18
extern const ::google::protobuf::internal::GeneratedMessageReflection* AdvanceViewTimeNotification_reflection_;   // 0x0000000141F66EF8
extern Deletable_00000001411FEE30* WhisperUpdatedNotification_default_instance_;   // 0x0000000141E0FE00
extern const ::google::protobuf::internal::GeneratedMessageReflection* WhisperUpdatedNotification_reflection_;   // 0x0000000141F66EE0
extern Deletable_00000001411FEE30* AdvanceClearTimeNotification_default_instance_;   // 0x0000000141E0FE28
extern const ::google::protobuf::internal::GeneratedMessageReflection* AdvanceClearTimeNotification_reflection_;   // 0x0000000141F66EE8

// 0x00000001411FEE30
void sub_00000001411FEE30()
{
    delete WhisperNotification_default_instance_;
    delete ((Deletable_00000001411FEE30*)WhisperNotification_reflection_);
    delete WhisperEchoNotification_default_instance_;
    delete ((Deletable_00000001411FEE30*)WhisperEchoNotification_reflection_);
    delete TypingIndicatorNotification_default_instance_;
    delete ((Deletable_00000001411FEE30*)TypingIndicatorNotification_reflection_);
    delete AdvanceViewTimeNotification_default_instance_;
    delete ((Deletable_00000001411FEE30*)AdvanceViewTimeNotification_reflection_);
    delete WhisperUpdatedNotification_default_instance_;
    delete ((Deletable_00000001411FEE30*)WhisperUpdatedNotification_reflection_);
    delete AdvanceClearTimeNotification_default_instance_;
    delete ((Deletable_00000001411FEE30*)AdvanceClearTimeNotification_reflection_);
}
