// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141202AD0
{
    virtual ~Deletable_0000000141202AD0();
};

extern Deletable_0000000141202AD0* Whisper_default_instance_;   // 0x0000000141E0FE40
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Whisper_reflection_;   // 0x0000000141F66F28
extern Deletable_0000000141202AD0* WhisperView_default_instance_;   // 0x0000000141E0FE38
extern const ::google::protobuf::internal::GeneratedMessageReflection* WhisperView_reflection_;   // 0x0000000141F66F30
extern Deletable_0000000141202AD0* SendOptions_default_instance_;   // 0x0000000141E0FE30
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendOptions_reflection_;   // 0x0000000141F66F38

// 0x0000000141202AD0
void sub_0000000141202AD0()
{
    delete Whisper_default_instance_;
    delete ((Deletable_0000000141202AD0*)Whisper_reflection_);
    delete WhisperView_default_instance_;
    delete ((Deletable_0000000141202AD0*)WhisperView_reflection_);
    delete SendOptions_default_instance_;
    delete ((Deletable_0000000141202AD0*)SendOptions_reflection_);
}
