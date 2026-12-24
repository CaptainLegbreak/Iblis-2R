// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014117E290
{
    virtual ~Deletable_000000014117E290();
};

extern Deletable_000000014117E290* Whisper_default_instance_;   // 0x0000000141D20C18
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Whisper_reflection_;   // 0x0000000141E77CB8
extern Deletable_000000014117E290* WhisperView_default_instance_;   // 0x0000000141D20C10
extern const ::google::protobuf::internal::GeneratedMessageReflection* WhisperView_reflection_;   // 0x0000000141E77CC0
extern Deletable_000000014117E290* SendOptions_default_instance_;   // 0x0000000141D20C08
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendOptions_reflection_;   // 0x0000000141E77CC8

// 0x000000014117E290
void sub_000000014117E290()
{
    delete Whisper_default_instance_;
    delete ((Deletable_000000014117E290*)Whisper_reflection_);
    delete WhisperView_default_instance_;
    delete ((Deletable_000000014117E290*)WhisperView_reflection_);
    delete SendOptions_default_instance_;
    delete ((Deletable_000000014117E290*)SendOptions_reflection_);
}
