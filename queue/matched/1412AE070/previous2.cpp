// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412AE070
{
    virtual ~Deletable_00000001412AE070();
};

extern Deletable_00000001412AE070* SubscribeNotification_default_instance_;   // 0x0000000141E104C8
extern Deletable_00000001412AE070* g_0000000141F67D80;   // 0x0000000141F67D80
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412AE070* StateChangedNotification_default_instance_;   // 0x0000000141E104D0
extern Deletable_00000001412AE070* g_0000000141F67D98;   // 0x0000000141F67D98
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412AE070
void sub_00000001412AE070()
{
    delete SubscribeNotification_default_instance_;
    delete g_0000000141F67D80;
    delete StateChangedNotification_default_instance_;
    delete g_0000000141F67D98;
}
