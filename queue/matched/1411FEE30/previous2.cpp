// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411FEE30
{
    virtual ~Deletable_00000001411FEE30();
};

extern Deletable_00000001411FEE30* WhisperNotification_default_instance_;   // 0x0000000141E0FE10
extern Deletable_00000001411FEE30* g_0000000141F66EC8;   // 0x0000000141F66EC8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411FEE30* WhisperEchoNotification_default_instance_;   // 0x0000000141E0FE08
extern Deletable_00000001411FEE30* g_0000000141F66F10;   // 0x0000000141F66F10
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411FEE30* TypingIndicatorNotification_default_instance_;   // 0x0000000141E0FE20
extern Deletable_00000001411FEE30* g_0000000141F66ED8;   // 0x0000000141F66ED8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411FEE30* AdvanceViewTimeNotification_default_instance_;   // 0x0000000141E0FE18
extern Deletable_00000001411FEE30* g_0000000141F66EF8;   // 0x0000000141F66EF8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411FEE30* WhisperUpdatedNotification_default_instance_;   // 0x0000000141E0FE00
extern Deletable_00000001411FEE30* g_0000000141F66EE0;   // 0x0000000141F66EE0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001411FEE30* AdvanceClearTimeNotification_default_instance_;   // 0x0000000141E0FE28
extern Deletable_00000001411FEE30* g_0000000141F66EE8;   // 0x0000000141F66EE8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001411FEE30
void sub_00000001411FEE30()
{
    delete WhisperNotification_default_instance_;
    delete g_0000000141F66EC8;
    delete WhisperEchoNotification_default_instance_;
    delete g_0000000141F66F10;
    delete TypingIndicatorNotification_default_instance_;
    delete g_0000000141F66ED8;
    delete AdvanceViewTimeNotification_default_instance_;
    delete g_0000000141F66EF8;
    delete WhisperUpdatedNotification_default_instance_;
    delete g_0000000141F66EE0;
    delete AdvanceClearTimeNotification_default_instance_;
    delete g_0000000141F66EE8;
}
