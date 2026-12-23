// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141202AD0
{
    virtual ~Deletable_0000000141202AD0();
};

extern Deletable_0000000141202AD0* Whisper_default_instance_;   // 0x0000000141E0FE40
extern Deletable_0000000141202AD0* Whisper_reflection_;   // 0x0000000141F66F28
extern Deletable_0000000141202AD0* WhisperView_default_instance_;   // 0x0000000141E0FE38
extern Deletable_0000000141202AD0* WhisperView_reflection_;   // 0x0000000141F66F30
extern Deletable_0000000141202AD0* SendOptions_default_instance_;   // 0x0000000141E0FE30
extern Deletable_0000000141202AD0* SendOptions_reflection_;   // 0x0000000141F66F38

// 0x0000000141202AD0
void sub_0000000141202AD0()
{
    delete Whisper_default_instance_;
    delete Whisper_reflection_;
    delete WhisperView_default_instance_;
    delete WhisperView_reflection_;
    delete SendOptions_default_instance_;
    delete SendOptions_reflection_;
}
